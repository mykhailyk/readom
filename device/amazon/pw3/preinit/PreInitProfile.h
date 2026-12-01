// SPDX-License-Identifier: Apache-2.0
#ifndef PREINIT_PROFILE_H
#define PREINIT_PROFILE_H
#include <string.h>
#ifdef KOA3_PREINIT_PROFILE
#define FAT_MOUNT "/koa3-user"
#define CONF_PATH "/koa3-preinit.conf"
#define PREINIT_DATA_CONF "/koa3-testdata.conf"
#define PREINIT_CONTRACT "KOA3_TESTFILE_INIT_V10_DM_CLUSTER_EXTENTS_FAT_RO_KEPT_DATA_SIZED_IMAGES_SYSTEM_STAMP_BACKGROUND_RECHECK_FAT_CROSSLINK_OPTIONAL_REPORT_AREA_IMAGE_OWNS_APP_CODE_THREE_KEY_CMDLINE_NO_PARTITIONING"
static inline int preinit_release_ok(const char *release) {
    return strcmp(release, "4.1.15-lab126") == 0;
}
#else
#define FAT_MOUNT "/pw3-user"
#define CONF_PATH "/pw3-preinit.conf"
#define PREINIT_DATA_CONF "/pw3-testdata.conf"
#define PREINIT_CONTRACT "PW3_TESTFILE_INIT_V10_DM_CLUSTER_EXTENTS_FAT_RO_KEPT_DATA_SIZED_IMAGES_SYSTEM_STAMP_BACKGROUND_RECHECK_FAT_CROSSLINK_OPTIONAL_REPORT_AREA_IMAGE_OWNS_APP_CODE_THREE_KEY_CMDLINE_NO_PARTITIONING"
static inline int preinit_release_ok(const char *release) {
    return strstr(release, "-pw3-android81") != NULL;
}
#endif
#endif
