/* SPDX-License-Identifier: GPL-2.0-only */
#include "identity.h"
#include "target-lock.h"
enum koa3_quiesce_profile koa3_observed_profile(const struct koa3_identity *id)
{
    static const unsigned char expected[32]=K2S_FDT_SHA256;
    if (!id || !id->release || !id->version || !id->machine ||
        strcmp(id->release,K2S_STOCK_RELEASE) ||
        strcmp(id->version,K2S_STOCK_VERSION) ||
        strcmp(id->machine,K2S_STOCK_MACHINE) ||
        id->fdt_bytes!=K2S_FDT_BYTES ||
        memcmp(id->fdt_sha256,expected,sizeof(expected)))
        return KOA3_Q_PROFILE_UNKNOWN;
    return KOA3_Q_PROFILE_KOA3;
}
