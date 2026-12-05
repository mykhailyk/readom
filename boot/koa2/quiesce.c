/* SPDX-License-Identifier: GPL-2.0-only */
#include "quiesce.h"
int koa2_quiesce_check(const struct koa2_quiesce *q)
{
    unsigned i;
    if (!q) return KOA2_BOUNDS;
    for (i = 0; i < KOA2_Q_COUNT; i++) {
        if (!q->step[i].run || !q->step[i].name) return KOA2_FORMAT;
        /* A reversible step without an undo would leave the stock system
         * changed with no way back; an undo past the point of no return would
         * claim one that does not exist. */
        if ((i < KOA2_Q_IRREVERSIBLE) != (q->step[i].undo != NULL)) return KOA2_FORMAT;
    }
    return KOA2_OK;
}
int koa2_quiesce_run(struct koa2_quiesce *q)
{
    unsigned i;
    int rc;
    if (!q) return KOA2_BOUNDS;
    q->done = q->undone = 0;
    q->failed_step = q->undo_failed_step = -1;
    q->failed_result = q->undo_failed_result = 0;
    if ((rc = koa2_quiesce_check(q))) {
        q->failed_result = rc;
        return rc;
    }
    for (i = 0; i < KOA2_Q_COUNT; i++) {
        rc = q->step[i].run(q->context);
        if (rc) {
            q->failed_step = (int)i;
            q->failed_result = rc;
            break;
        }
        q->done = i + 1;
    }
    if (q->failed_step < 0) return KOA2_OK;
    /* The callback may have changed cache state before reporting failure.
     * At that point driver callbacks cannot safely restore the stock system. */
    if (q->failed_step >= KOA2_Q_IRREVERSIBLE) return q->failed_result;
    i = q->done;
    while (i--) {
        int undo;
        undo = q->step[i].undo(q->context);
        if (undo) {
            if (q->undo_failed_step < 0) {
                q->undo_failed_step = (int)i;
                q->undo_failed_result = undo;
            }
            continue;
        }
        q->undone++;
    }
    return q->failed_result;
}
