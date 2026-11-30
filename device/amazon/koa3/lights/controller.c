/* SPDX-License-Identifier: Apache-2.0 */
#include <cutils/properties.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/stat.h>

#ifndef KOA3_SYSFS_ROOT
#define KOA3_SYSFS_ROOT "/sys/class/backlight"
#endif
#ifndef KOA3_CALIBRATION
#define KOA3_CALIBRATION "/vendor/etc/koa3-frontlight.bin"
#endif

#include "controller.h"

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static uint16_t tables[2][3][26][25];
static const char *channels[] = {"max77796-bl", "lm3697-bl0", "lm3697-bl1"};

static int read_level(unsigned channel, unsigned *value)
{
    char path[256], text[32];
    snprintf(path, sizeof(path), "%s/%s/brightness", KOA3_SYSFS_ROOT, channels[channel]);
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -errno;
    ssize_t count;
    do { count = read(fd, text, sizeof(text) - 1); } while (count < 0 && errno == EINTR);
    int result = count < 0 ? -errno : -EIO;
    close(fd);
    if (count <= 0) return result;
    text[count] = 0;
    char *end;
    errno = 0;
    unsigned long parsed = strtoul(text, &end, 10);
    unsigned maximum = channel == 0 ? 4095 : 2047;
    if (errno || end == text || (*end != '\n' && *end != 0) || parsed > maximum)
        return -EINVAL;
    *value = (unsigned)parsed;
    return 0;
}

static int write_level(unsigned channel, unsigned value)
{
    char path[256], text[16];
    snprintf(path, sizeof(path), "%s/%s/brightness", KOA3_SYSFS_ROOT, channels[channel]);
    int fd = open(path, O_WRONLY | O_CLOEXEC | O_TRUNC);
    if (fd < 0) return -errno;
    int length = snprintf(text, sizeof(text), "%u\n", value);
    ssize_t count;
    do { count = write(fd, text, length); } while (count < 0 && errno == EINTR);
    int result = count == length ? 0 : (count < 0 ? -errno : -EIO);
    close(fd);
    return result;
}

#ifndef KOA3_LIGHT_STATE
#define KOA3_LIGHT_STATE "/dev/koa3-frontlight-state"
#endif
static int calibrated, state_fd;
static struct shared_state {
    unsigned asleep, have_request, requested[3];
} *state;

/* HIDL lights and power may live in different processes. */
static int lock_state(void)
{
    pthread_mutex_lock(&lock);
    state_fd = open(KOA3_LIGHT_STATE, O_RDWR | O_CLOEXEC);
    if (state_fd < 0) goto failed;
    if (flock(state_fd, LOCK_EX)) goto close_failed;
    struct stat info;
    if (fstat(state_fd, &info)) goto close_failed;
    if (info.st_size <= 1) {
        if (ftruncate(state_fd, 0) || ftruncate(state_fd, sizeof(*state))) goto close_failed;
    } else if (info.st_size != sizeof(*state)) {
        errno = EINVAL;
        goto close_failed;
    }
    state = mmap(NULL, sizeof(*state), PROT_READ | PROT_WRITE, MAP_SHARED, state_fd, 0);
    if (state == MAP_FAILED) goto close_failed;
    return 0;
close_failed: {
    int error = errno;
    close(state_fd);
    errno = error;
}
failed: {
    int error = errno;
    pthread_mutex_unlock(&lock);
    return -error;
}
}

static void unlock_state(void)
{
    munmap(state, sizeof(*state));
    close(state_fd);
    pthread_mutex_unlock(&lock);
}

static int apply_levels(const unsigned values[3])
{
    unsigned previous[3];
    int result = 0;
    for (unsigned channel = 0; channel < 3; ++channel) {
        result = read_level(channel, &previous[channel]);
        if (result) return result;
    }
    for (unsigned channel = 0; channel < 3; ++channel) {
        result = write_level(channel, values[channel]);
        if (result) {
            // A failed write may have changed hardware. Restore every channel.
            for (unsigned restore = 0; restore < 3; ++restore)
                if (write_level(restore, previous[restore])) result = -EIO;
            return result;
        }
    }
    return result;
}

int koa3_set_color(unsigned color)
{
    unsigned brightness = (77 * ((color >> 16) & 255) + 150 * ((color >> 8) & 255) +
                           29 * (color & 255) + 128) >> 8;
    // Android 1..255 spans the stock slider 1..24. Level 25 is stock turbo.
    unsigned level = brightness ? 1 + ((brightness - 1) * 23 + 127) / 254 : 0;
    int warmth = property_get_int32("persist.sys.koa3.warmth", 0);
    if (warmth < 0) warmth = 0;
    if (warmth > 24) warmth = 24;
    unsigned mode = property_get_bool("persist.sys.koa3.night_light", 0) ? 1 : 0;
    unsigned values[3];
    int result = lock_state();
    if (result) return result;
    if (!calibrated) {
        unlock_state();
        return -ENODATA;
    }
    for (unsigned channel = 0; channel < 3; ++channel)
        values[channel] = tables[mode][channel][level][warmth];
    result = state->asleep ? 0 : apply_levels(values);
    if (!result) {
        memcpy(state->requested, values, sizeof(state->requested));
        state->have_request = 1;
    }
    unlock_state();
    return result;
}

int koa3_set_interactive(int on)
{
    int result = lock_state();
    if (result) return result;
    if (!state->have_request) {
        for (unsigned channel = 0; channel < 3; ++channel) {
            result = read_level(channel, &state->requested[channel]);
            if (result) goto done;
        }
        state->have_request = 1;
    }
    const unsigned dark[3] = {0};
    result = apply_levels(on ? state->requested : dark);
    if (!result) state->asleep = !on;
done:
    unlock_state();
    return result;
}

int koa3_load_calibration(void)
{
    uint16_t candidate[2][3][26][25];
    FILE *file = fopen(KOA3_CALIBRATION, "rb");
    if (!file) return -errno;
    int valid = fread(candidate, 1, sizeof(candidate), file) == sizeof(candidate) &&
                fgetc(file) == EOF && !ferror(file);
    fclose(file);
    if (!valid) return -EINVAL;
    for (unsigned mode = 0; mode < 2; ++mode)
        for (unsigned channel = 0; channel < 3; ++channel)
            for (unsigned level = 0; level < 26; ++level)
                for (unsigned warmth = 0; warmth < 25; ++warmth)
                    if (candidate[mode][channel][level][warmth] > (channel ? 2047 : 4095) ||
                        (!level && candidate[mode][channel][level][warmth]))
                        return -EINVAL;
    pthread_mutex_lock(&lock);
    memcpy(tables, candidate, sizeof(tables));
    calibrated = 1;
    pthread_mutex_unlock(&lock);
    return 0;
}
