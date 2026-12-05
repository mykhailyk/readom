/* SPDX-License-Identifier: GPL-2.0-only */
#include "identity.h"
#include "target-lock.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    static const unsigned char expected[32]=K2S_FDT_SHA256;
    struct koa3_identity id={K2S_STOCK_RELEASE,K2S_STOCK_VERSION,K2S_STOCK_MACHINE,K2S_FDT_BYTES,{0}};
    memcpy(id.fdt_sha256,expected,32);
    assert(koa3_observed_profile(&id)==KOA3_Q_PROFILE_KOA3);
    assert(koa3_observed_profile(NULL)==KOA3_Q_PROFILE_UNKNOWN);
    id.release=NULL; assert(koa3_observed_profile(&id)==KOA3_Q_PROFILE_UNKNOWN);
    id.release="4.1.15-lab126-extra"; assert(koa3_observed_profile(&id)==KOA3_Q_PROFILE_UNKNOWN);
    id.release=K2S_STOCK_RELEASE;
    id.version="different stock build"; assert(koa3_observed_profile(&id)==KOA3_Q_PROFILE_UNKNOWN);
    id.version=K2S_STOCK_VERSION;
    id.machine="armv8l"; assert(koa3_observed_profile(&id)==KOA3_Q_PROFILE_UNKNOWN);
    id.machine=K2S_STOCK_MACHINE;
    id.fdt_bytes--; assert(koa3_observed_profile(&id)==KOA3_Q_PROFILE_UNKNOWN);
    id.fdt_bytes+=2; assert(koa3_observed_profile(&id)==KOA3_Q_PROFILE_UNKNOWN);
    id.fdt_bytes--;
    for(unsigned i=0;i<32;i++) {
        id.fdt_sha256[i]^=1;
        assert(koa3_observed_profile(&id)==KOA3_Q_PROFILE_UNKNOWN);
        id.fdt_sha256[i]^=1;
    }
    assert(koa3_observed_profile(&id)==KOA3_Q_PROFILE_KOA3);
    puts("PASS: exact release/version/machine/FDT size and every digest byte; no caller profile flag");
    return 0;
}
