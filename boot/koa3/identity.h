/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef KOA3_IDENTITY_H
#define KOA3_IDENTITY_H
#include "quiesce-gate.h"
struct koa3_identity {
    const char *release, *version, *machine;
    size_t fdt_bytes;
    unsigned char fdt_sha256[32];
};
/* Derive an observed profile from all independently pinned identity fields.
 * This checks supplied evidence, not its freshness or authenticity. The native
 * preflight obtains runtime evidence itself; captured evidence stays captured.
 * target-lock.h is supplied by the exact audited staging candidate build. */
enum koa3_quiesce_profile koa3_observed_profile(const struct koa3_identity *id);
#endif
