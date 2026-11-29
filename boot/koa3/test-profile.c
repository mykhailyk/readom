/* SPDX-License-Identifier: GPL-2.0-only */
#include "contract.h"
#include <assert.h>
#include <stdio.h>
static int allowed(uint64_t start, uint64_t size) {
    return koa2_range_allowed((struct koa2_range){start,size},
        koa2_measured_ram,KOA2_MEASURED_RAM_COUNT,
        koa2_measured_excluded,KOA2_MEASURED_EXCLUDED_COUNT);
}
int main(void) {
    unsigned i;
    assert(allowed(0x80c10000u,0x1000u)!=KOA2_OK);
    assert(allowed(0x80c19000u,0x1000u)!=KOA2_OK);
    assert(allowed(0x80c1a000u,0x1000u)==KOA2_OK);
    assert(allowed(0x9d68a000u,0xc080u)!=KOA2_OK);
    assert(allowed(0x9d696000u,0x1000u)!=KOA2_OK);
    assert(allowed(0x9d69a000u,0x551a00u)!=KOA2_OK);
    assert(allowed(0x9c000000u,0x500000u)!=KOA2_OK);
    assert(allowed(0x9ffff000u,0x2000u)!=KOA2_OK);
    for(i=0;i<KOA2_MEASURED_EXCLUDED_COUNT;i++) {
        const struct koa2_range x=koa2_measured_excluded[i];
        assert(allowed(x.start,1)!=KOA2_OK);
        assert(allowed(x.start+x.size-1,1)!=KOA2_OK);
    }
    puts("KOA3 profile: kernel-end regression, FDT padding, initrd, EPDC and exclusion boundaries passed");
    return 0;
}
