#include "../PreInitProfile.h"
#include <assert.h>
int main(void) {
#ifdef KOA3_PREINIT_PROFILE
    assert(preinit_release_ok("4.1.15-lab126"));
    assert(!preinit_release_ok("4.1.15-lab126-other"));
    assert(!preinit_release_ok("3.0.35-pw3-android81"));
    assert(strcmp(CONF_PATH, "/koa3-preinit.conf") == 0);
    assert(strcmp(FAT_MOUNT, "/koa3-user") == 0);
#else
    assert(preinit_release_ok("3.0.35-pw3-android81"));
    assert(!preinit_release_ok("4.1.15-lab126"));
    assert(strcmp(CONF_PATH, "/pw3-preinit.conf") == 0);
    assert(strcmp(FAT_MOUNT, "/pw3-user") == 0);
#endif
    assert(!preinit_release_ok(""));
    return 0;
}
