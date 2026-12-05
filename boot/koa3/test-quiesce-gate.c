/* SPDX-License-Identifier: GPL-2.0-only */
/* Synthetic callbacks; no device or execute claim. */
#include "quiesce-gate.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct counters { unsigned run, undo; int fail; };
static int run(void *p)
{
    struct counters *c = p;
    return (int)c->run++ == c->fail ? -21 : 0;
}
static int undo(void *p) { ((struct counters *)p)->undo++; return 0; }
static struct koa2_quiesce_state good(void)
{
    struct koa2_quiesce_state s;
    memset(&s,0,sizeof(s));
    s.online_cpus = s.expected_cpus = s.rootfs_readonly = 1;
    s.drivers_checked = KOA2_Q_DRIVER_COUNT;
    return s;
}
static struct koa2_quiesce table(struct counters *c)
{
    struct koa2_quiesce q;
    unsigned i;
    memset(&q,0,sizeof(q)); q.context = c;
    for (i=0;i<KOA2_Q_COUNT;i++) {
        q.step[i].run=run; q.step[i].undo=i<KOA2_Q_IRREVERSIBLE?undo:NULL;
        q.step[i].name="synthetic-step";
    }
    q.done=KOA2_Q_COUNT; q.undone=7; q.failed_step=8;
    q.failed_result=-42; q.undo_failed_step=5; q.undo_failed_result=-43;
    return q;
}
static void refused(enum koa3_quiesce_profile requested,
                    enum koa3_quiesce_profile observed,
                    struct koa2_quiesce_state *s,int expected)
{
    struct counters c={0,0,-1}; struct koa2_quiesce q=table(&c);
    struct koa2_quiesce_ops before[KOA2_Q_COUNT];
    memcpy(before,q.step,sizeof(before));
    assert(koa3_quiesce_run_profile(requested,observed,s,&q)==expected);
    assert(c.run==0 && c.undo==0 && q.context==&c);
    assert(!memcmp(before,q.step,sizeof(before)));
    assert(q.done==0 && q.undone==0 && q.failed_step==-1);
    assert(q.failed_result==expected && q.undo_failed_step==-1 && q.undo_failed_result==0);
}
int main(void)
{
    struct koa2_quiesce_state s=good();
    struct counters c={0,0,-1}; struct koa2_quiesce q=table(&c);
    refused(KOA3_Q_PROFILE_UNKNOWN,KOA3_Q_PROFILE_UNKNOWN,&s,KOA2_IDENTITY);
    refused(KOA3_Q_PROFILE_PW3,KOA3_Q_PROFILE_PW3,&s,KOA2_IDENTITY);
    refused((enum koa3_quiesce_profile)99,(enum koa3_quiesce_profile)99,&s,KOA2_IDENTITY);
    refused(KOA3_Q_PROFILE_KOA2,KOA3_Q_PROFILE_KOA3,&s,KOA2_IDENTITY);
    refused(KOA3_Q_PROFILE_KOA3,KOA3_Q_PROFILE_KOA2,&s,KOA2_IDENTITY);
    refused(KOA3_Q_PROFILE_KOA3,KOA3_Q_PROFILE_KOA3,&s,KOA3_Q_UNPORTED);
    refused(KOA3_Q_PROFILE_KOA3,KOA3_Q_PROFILE_KOA3,NULL,KOA3_Q_UNPORTED);
    s.rootfs_readonly=0;
    refused(KOA3_Q_PROFILE_KOA2,KOA3_Q_PROFILE_KOA2,&s,KOA2_RANGE);
    s=good(); s.seconds_since_feed=KOA2_Q_FEED_WINDOW_SECONDS+1;
    refused(KOA3_Q_PROFILE_KOA2,KOA3_Q_PROFILE_KOA2,&s,KOA2_RANGE);
    refused(KOA3_Q_PROFILE_KOA2,KOA3_Q_PROFILE_KOA2,NULL,KOA2_BOUNDS);
    q.step[0].run=NULL; s=good();
    assert(koa3_quiesce_run_profile(KOA3_Q_PROFILE_KOA2,KOA3_Q_PROFILE_KOA2,&s,&q)==KOA2_FORMAT);
    assert(q.done==0 && q.failed_result==KOA2_FORMAT && c.run==0 && c.undo==0);
    assert(koa3_quiesce_run_profile(KOA3_Q_PROFILE_KOA2,KOA3_Q_PROFILE_KOA2,&s,NULL)==KOA2_BOUNDS);
    q=table(&c);
    assert(koa3_quiesce_run_profile(KOA3_Q_PROFILE_KOA2,KOA3_Q_PROFILE_KOA2,&s,&q)==0);
    assert(c.run==KOA2_Q_COUNT && c.undo==0 && q.done==KOA2_Q_COUNT);
    c.run=c.undo=0; c.fail=KOA2_Q_VERIFY; q=table(&c);
    assert(koa3_quiesce_run_profile(KOA3_Q_PROFILE_KOA2,KOA3_Q_PROFILE_KOA2,&s,&q)==-21);
    assert(q.failed_step==KOA2_Q_VERIFY && q.done==KOA2_Q_VERIFY);
    assert(c.undo==q.done && q.undone==q.done && q.done<KOA2_Q_IRREVERSIBLE);
    /* Reuse a completed/refused transaction: KOA3 still cannot run callbacks. */
    c.run=c.undo=0;
    assert(koa3_quiesce_run_profile(KOA3_Q_PROFILE_KOA3,KOA3_Q_PROFILE_KOA3,&s,&q)==KOA3_Q_UNPORTED);
    assert(c.run==0 && c.undo==0 && q.done==0 && q.undone==0 && q.failed_step==-1);
    puts("PASS: explicit quiesce profiles, KOA3 unported/PW3/mismatch refusals, legacy delegation and rollback; synthetic callbacks only");
    return 0;
}
