// SPDX-License-Identifier: Apache-2.0
#ifndef PREINIT_PROFILE_H
#define PREINIT_PROFILE_H
#include <string.h>
#ifdef KOA3_PREINIT_PROFILE
#define FAT_MOUNT "/koa3-user"
#define CONF_PATH "/koa3-preinit.conf"
static inline int preinit_release_ok(const char *release) {
    return strcmp(release, "4.1.15-lab126") == 0;
}
#else
#define FAT_MOUNT "/pw3-user"
#define CONF_PATH "/pw3-preinit.conf"
static inline int preinit_release_ok(const char *release) {
    return strstr(release, "-pw3-android81") != NULL;
}
#endif
#endif
