#include "../PreInitProfile.h"
#include "../../initcheck/InitCheckProfile.h"
#include <assert.h>
int main(void) {
#ifdef KOA3_PREINIT_PROFILE
    assert(strncmp(PREINIT_CONTRACT, "KOA3_", 5) == 0);
    assert(strcmp(INITCHECK_PROPERTY_PREFIX, "sys.koa3.") == 0);
    assert(strcmp(INITCHECK_USER_DEVICE, "/dev/block/mmcblk2p7") == 0);
    assert(strcmp(INITCHECK_USER_SIZE, "/sys/class/block/mmcblk2p7/size") == 0);
    assert(strcmp(PREINIT_DATA_CONF, "/koa3-testdata.conf") == 0);
    assert(preinit_release_ok("4.1.15-lab126"));
    assert(!preinit_release_ok("4.1.15-lab126-other"));
    assert(!preinit_release_ok("3.0.35-pw3-android81"));
    assert(strcmp(CONF_PATH, "/koa3-preinit.conf") == 0);
    assert(strcmp(FAT_MOUNT, "/koa3-user") == 0);
    assert(strcmp(PREINIT_CMDLINE_RDINIT, "rdinit=/koa3-testfile-init") == 0);
    assert(strcmp(PREINIT_CMDLINE_HARDWARE, "androidboot.hardware=koa3") == 0);
    assert(strcmp(PREINIT_CMDLINE_INIT_RC, "androidboot.init_rc=/init.koa3-main.rc") == 0);
    { static const char *n[] = PREINIT_BLOCK_NAMES; assert(sizeof(n) / sizeof(n[0]) == 10);
      assert(strcmp(n[7], PREINIT_USER_PART) == 0 && strcmp(PREINIT_USER_PART, "mmcblk2p7") == 0);
      assert(strcmp(PREINIT_DISK, "mmcblk2") == 0 && strcmp(PREINIT_PART_PREFIX, "mmcblk2p") == 0); }
#else
    assert(strcmp(INITCHECK_PROPERTY_PREFIX, "sys.pw3.") == 0);
    assert(strcmp(INITCHECK_USER_DEVICE, "/dev/block/mmcblk0p4") == 0);
    assert(strncmp(PREINIT_CONTRACT, "PW3_", 4) == 0);
    assert(strcmp(PREINIT_DATA_CONF, "/pw3-testdata.conf") == 0);
    assert(preinit_release_ok("3.0.35-pw3-android81"));
    assert(!preinit_release_ok("4.1.15-lab126"));
    assert(strcmp(CONF_PATH, "/pw3-preinit.conf") == 0);
    assert(strcmp(FAT_MOUNT, "/pw3-user") == 0);
    assert(strcmp(PREINIT_CMDLINE_RDINIT, "rdinit=/pw3-testfile-init") == 0);
    assert(strcmp(PREINIT_CMDLINE_HARDWARE, "androidboot.hardware=pw3") == 0);
    assert(strcmp(PREINIT_CMDLINE_INIT_RC, "androidboot.init_rc=/init.pw3-main.rc") == 0);
    { static const char *n[] = PREINIT_BLOCK_NAMES; assert(sizeof(n) / sizeof(n[0]) == 7);
      assert(strcmp(PREINIT_USER_PART, "mmcblk0p4") == 0 && strcmp(PREINIT_DISK, "mmcblk0") == 0); }
#endif
    assert(!preinit_release_ok(""));
    return 0;
}
