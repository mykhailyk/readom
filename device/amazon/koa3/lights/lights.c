/* SPDX-License-Identifier: Apache-2.0 */
#include <hardware/lights.h>
#include <cutils/properties.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifndef KOA3_SYSFS_ROOT
#define KOA3_SYSFS_ROOT "/sys/class/backlight"
#endif
#ifndef KOA3_CALIBRATION
#define KOA3_CALIBRATION "/vendor/etc/koa3-frontlight.bin"
#endif

#include "controller.h"

static int set_light(struct light_device_t *device, const struct light_state_t *state)
{
    if (!device || !state || state->flashMode != LIGHT_FLASH_NONE) return -EINVAL;
    return koa3_set_color(state->color);
}

static int close_light(struct hw_device_t *device)
{
    free(device);
    return 0;
}

static int open_light(const struct hw_module_t *module, const char *name,
                      struct hw_device_t **output)
{
    if (!module || !name || !output || strcmp(name, LIGHT_ID_BACKLIGHT)) return -EINVAL;
    *output = NULL;
    int result = koa3_load_calibration();
    if (result) return result;
    struct light_device_t *device = calloc(1, sizeof(*device));
    if (!device) return -ENOMEM;
    device->common.tag = HARDWARE_DEVICE_TAG;
    device->common.version = LIGHTS_DEVICE_API_VERSION_1_0;
    device->common.module = (struct hw_module_t *)module;
    device->common.close = close_light;
    device->set_light = set_light;
    *output = &device->common;
    return 0;
}

static struct hw_module_methods_t methods = {.open = open_light};
struct hw_module_t HAL_MODULE_INFO_SYM = {
    .tag = HARDWARE_MODULE_TAG,
    .module_api_version = HARDWARE_MODULE_API_VERSION(1, 0),
    .hal_api_version = HARDWARE_HAL_API_VERSION,
    .id = LIGHTS_HARDWARE_MODULE_ID,
    .name = "KOA3 calibrated frontlight",
    .author = "KOA3 local port",
    .methods = &methods,
};
