/* Real KOA3 geometry from diagnostics/koa3-geometry-audit.I0rD7l (FW 5.18.2.1.1).
 * Build: gcc -std=gnu11 -DKOA3_PREINIT_PROFILE -I<openssl stub> koa3_config_test.c */
#ifndef KOA3_PREINIT_PROFILE
#error "build with -DKOA3_PREINIT_PROFILE"
#endif
#define main preinit_main
#include "../PreInit.c"
#undef main
#include <assert.h>
int SHA256_Init(SHA256_CTX*c){(void)c;return 1;} int SHA256_Update(SHA256_CTX*c,const void*d,size_t n){(void)c;(void)d;(void)n;return 1;}
int SHA256_Final(unsigned char*o,SHA256_CTX*c){(void)o;(void)c;return 1;} unsigned char *SHA256(const unsigned char*d,size_t n,unsigned char*o){(void)d;(void)n;return o;}
static const char *H="0000000000000000000000000000000000000000000000000000000000000000";
static int try(const char *blocks, const char *release) {
    char buf[8192]; FILE *f = fopen("/tmp/koa3_config_test.conf", "w");
    fprintf(f, "schema=1\nsystem_path=android/system.img\nsystem_size=1073741824\nsystem_sha256=%s\ninit_sha256=%s\n"
               "cmdline_sha256=%s\nkernel_release=%s\nfat_offset=8192\nfat_sizelimit=0\nadb_key_sha256=none\n%s", H, H, H, release, blocks);
    fclose(f); (void)buf; struct config c; return parse_config("/tmp/koa3_config_test.conf", &c) ? (int)c.block_count : -1;
}
int main(void) {
    const char *koa3 = "block=mmcblk2:61071360:-\nblock=mmcblk2boot0:8192:-\nblock=mmcblk2boot1:8192:-\n"
        "block=mmcblk2p1:28672:575488\nblock=mmcblk2p2:28672:604160\nblock=mmcblk2p3:4096:632832\nblock=mmcblk2p4:8192:636928\n"
        "block=mmcblk2p5:1048576:645120\nblock=mmcblk2p6:2097152:1693696\nblock=mmcblk2p7:57280445:3790848\n";
    assert(try(koa3, "4.1.15-lab126") == 10);
    assert(-1 == try("block=mmcblk0:7733248:-\nblock=mmcblk0p4:6385664:1249280\n", "4.1.15-lab126"));
    assert(try(koa3, "3.0.35-pw3-android81") == -1);
    char overlap[2048]; strcpy(overlap, koa3); char *p = strstr(overlap, "mmcblk2p6:2097152:1693696"); memcpy(p, "mmcblk2p6:2097152:3790848", 25);
    assert(try(overlap, "4.1.15-lab126") == -1);
    puts("koa3 config test ok");
    return 0;
}
