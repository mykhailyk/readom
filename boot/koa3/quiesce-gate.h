/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef KOA3_QUIESCE_GATE_H
#define KOA3_QUIESCE_GATE_H
#include "quiesce.h"
#include "quiesce-verify.h"

/* Explicit identities, not flags that certify hardware. The caller must obtain
 * observed from its independently pinned device identity, never a CLI choice.
 * PW3 belongs to its separate native-PM path and must not fall through here. */
enum koa3_quiesce_profile {
    KOA3_Q_PROFILE_UNKNOWN = 0,
    KOA3_Q_PROFILE_KOA2 = 2,
    KOA3_Q_PROFILE_KOA3 = 3,
    KOA3_Q_PROFILE_PW3 = 13
};
enum { KOA3_Q_UNPORTED = -5 };

/* KOA3 always refuses: KOA2's four-driver list and watchdog assumptions are not
 * a KOA3 contract. Matching names or a perfect legacy observation cannot enable
 * it. A future implementation needs measured KOA3 operations and evidence, not
 * a boolean switch. No hardware is observed or stopped by the gate itself.
 *
 * KOA2 explicitly delegates to the existing verifier and transaction engine.
 * It retains their scope/limitations; success is not new hardware validation.
 * Every non-NULL attempt clears old outcomes, including profile/state refusal.
 * No run/undo callback occurs until profile, state and table checks pass. */
int koa3_quiesce_run_profile(enum koa3_quiesce_profile requested,
                            enum koa3_quiesce_profile observed,
                            const struct koa2_quiesce_state *state,
                            struct koa2_quiesce *transaction);
#endif
