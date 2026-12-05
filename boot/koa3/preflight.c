/* Read-only identity-to-quiesce-gate controller. No module loading, driver
 * operations, watchdog open, device-node creation or execute command exists. */
#define _GNU_SOURCE
#include "identity.h"
#include "sha256.h"
#include "target-lock.h"
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <unistd.h>

static int regular(int parent,const char *name)
{
    /* O_PATH checks the inode without invoking device open callbacks. Checking
     * fstat only AFTER O_RDONLY would already have started a watchdog if a
     * capture entry were a device node. Reopen the pinned regular inode through
     * procfs, not its replaceable original pathname. */
    int pin=openat(parent,name,O_PATH|O_NOFOLLOW|O_CLOEXEC),fd;
    struct stat st,opened;char link[64];
    if(pin<0)return -1;
    if(fstat(pin,&st)||!S_ISREG(st.st_mode)){close(pin);return -1;}
    snprintf(link,sizeof(link),"/proc/self/fd/%d",pin);
    fd=open(link,O_RDONLY|O_NONBLOCK|O_CLOEXEC);
    if(fd>=0&&(fstat(fd,&opened)||opened.st_dev!=st.st_dev||opened.st_ino!=st.st_ino||!S_ISREG(opened.st_mode))){close(fd);fd=-1;}
    close(pin);return fd;
}
static int text(int parent,const char *name,char value[65])
{
    int fd=regular(parent,name);char buffer[66];size_t used=0;ssize_t n;
    if(fd<0)return -1;
    while(used<sizeof(buffer)&&(n=read(fd,buffer+used,sizeof(buffer)-used))>0)used+=(size_t)n;
    close(fd);
    if(n<0||!used||used==sizeof(buffer))return -1;
    if(buffer[used-1]=='\n')used--;
    if(!used||used>=65||memchr(buffer,0,used)||memchr(buffer,'\n',used)||memchr(buffer,'\r',used))return -1;
    memcpy(value,buffer,used);value[used]=0;return 0;
}
static int digest(int parent,const char *name,struct koa3_identity *id)
{
    unsigned char buffer[4096];ssize_t n;size_t total=0;SHA256_CTX hash;
    int fd=regular(parent,name);
    if(fd<0)return -1;
    sha256_init(&hash);
    while((n=read(fd,buffer,sizeof(buffer)))>0){
        if((size_t)n>K2S_FDT_BYTES-total){close(fd);return -1;}
        sha256_update(&hash,buffer,(size_t)n);total+=(size_t)n;
    }
    close(fd);
    if(n<0||total!=K2S_FDT_BYTES)return -1;
    id->fdt_bytes=total;sha256_final(&hash,id->fdt_sha256);return 0;
}
int main(int argc,char **argv)
{
    struct koa3_identity id;struct koa2_quiesce q;
    struct utsname before,after;char release[65],version[65],machine[65];
    int capture=0,read_ok=0,parent=AT_FDCWD;
    memset(&id,0,sizeof(id));memset(&q,0,sizeof(q));
    if(argc==2&&!strcmp(argv[1],"--check")) {
        if(!uname(&before)){
            id.release=before.release;id.version=before.version;id.machine=before.machine;
            read_ok=!digest(AT_FDCWD,"/sys/firmware/fdt",&id)&&!uname(&after)&&
                !strcmp(before.release,after.release)&&!strcmp(before.version,after.version)&&!strcmp(before.machine,after.machine);
        }
    } else if(argc==3&&!strcmp(argv[1],"--check-capture")) {
        capture=1;
        parent=open(argv[2],O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC);
        if(parent>=0){
            read_ok=!text(parent,"kernel-release.txt",release)&&!text(parent,"kernel-version.txt",version)&&
                !text(parent,"machine.txt",machine)&&!digest(parent,"firmware.dtb",&id);
            id.release=release;id.version=version;id.machine=machine;close(parent);
        }
    } else {
        fputs("Use --check or --check-capture DIR; hardware execute is unavailable\n",stderr);
        return 2;
    }
    enum koa3_quiesce_profile observed=read_ok?koa3_observed_profile(&id):KOA3_Q_PROFILE_UNKNOWN;
    /* The requested target is fixed in the controller, never a CLI profile.
     * No legacy state is manufactured from KOA3 identity. The unported gate
     * must refuse before any callback; this controller has no such callbacks. */
    int rc=koa3_quiesce_run_profile(KOA3_Q_PROFILE_KOA3,observed,NULL,&q);
    printf("scope=%s identity_matched=%u observed_profile=%u gate=%d done=%u undone=%u execute_available=0 hardware_validated=0\n",
        capture?"captured-offline":"runtime",observed==KOA3_Q_PROFILE_KOA3,(unsigned)observed,rc,q.done,q.undone);
    /* A match is identity evidence only. Neither mode reports ready/success. */
    return 2;
}
