/* SPDX-License-Identifier: GPL-2.0-only */
#include "quiesce-gate.h"

int koa3_quiesce_run_profile(enum koa3_quiesce_profile requested,
                            enum koa3_quiesce_profile observed,
                            const struct koa2_quiesce_state *state,
                            struct koa2_quiesce *q)
{
    int rc;
    if (!q) return KOA2_BOUNDS;
    /* A rejected new attempt must not expose a prior committed/rollback state. */
    q->done = q->undone = 0;
    q->failed_step = q->undo_failed_step = -1;
    q->failed_result = q->undo_failed_result = 0;
    if (requested != observed ||
        (requested != KOA3_Q_PROFILE_KOA2 && requested != KOA3_Q_PROFILE_KOA3))
        rc = KOA2_IDENTITY;
    else if (requested == KOA3_Q_PROFILE_KOA3)
        rc = KOA3_Q_UNPORTED;
    else if ((rc = koa2_quiesce_verify(state)) == KOA2_OK)
        rc = koa2_quiesce_check(q);
    if (rc) {
        q->failed_result = rc;
        return rc;
    }
    return koa2_quiesce_run(q);
}
