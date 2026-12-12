// sched.h over the one process, which runs under SCHED_OTHER at priority 0 and is named by its id or
// by 0; each call checked for errno prints what it returned and the errno it set, 0 for none.
// SCHED_OTHER's priorities are 0 to 0 and SCHED_FIFO's and SCHED_RR's 1 to 32; a policy that is none
// answers EINVAL. Another pid names no process, ESRCH, nothing stored. The only parameters to set are
// priority 0, and the only policy SCHED_OTHER at it, answering the policy the process had: a policy
// that is none or a priority not the policy's answers EINVAL, SCHED_FIFO and SCHED_RR at a priority
// of theirs EPERM. The round-robin interval is 0 seconds. spawn.h, included before sched.h, shares
// struct sched_param with it, and sched.h declares each of its 8 functions with POSIX's type.
#include <spawn.h>
#include <sched.h>
#include <unistd.h>
#include "test.h"
#include "pthread_prelude.h"
static int n;
#define F(decl, name) do { decl = name; if (p) n++; } while (0)
static void er(int r) { pd(r); en(r ? errno : 0); errno = 0; }
int main(void) {
    struct sched_param sp;
    struct timespec t;
    pid_t me = getpid();

    errno = 0;
    er(sched_yield()); pd(sched_get_priority_min(SCHED_OTHER)); pd(sched_get_priority_max(SCHED_OTHER));
    pd(sched_get_priority_min(SCHED_FIFO)); pd(sched_get_priority_max(SCHED_FIFO));
    pd(sched_get_priority_min(SCHED_RR)); pd(sched_get_priority_max(SCHED_RR));
    er(sched_get_priority_min(3)); er(sched_get_priority_max(-1)); eol();

    sp.sched_priority = 99; er(sched_getparam(0, &sp)); pd(sp.sched_priority);
    sp.sched_priority = 99; er(sched_getparam(me, &sp)); pd(sp.sched_priority);
    sp.sched_priority = 99; er(sched_getparam(me + 1, &sp)); pd(sp.sched_priority); eol();

    sp.sched_priority = 0; er(sched_setparam(0, &sp)); er(sched_setparam(me, &sp)); er(sched_setparam(me + 1, &sp));
    sp.sched_priority = 1; er(sched_setparam(0, &sp)); eol();

    pd(sched_getscheduler(0) == SCHED_OTHER); pd(sched_getscheduler(me) == SCHED_OTHER);
    er(sched_getscheduler(me + 1)); eol();

    sp.sched_priority = 0; pd(sched_setscheduler(0, SCHED_OTHER, &sp) == SCHED_OTHER);
    er(sched_setscheduler(me + 1, SCHED_OTHER, &sp)); er(sched_setscheduler(0, SCHED_FIFO, &sp));
    er(sched_setscheduler(0, 3, &sp));
    sp.sched_priority = 1; er(sched_setscheduler(me, SCHED_OTHER, &sp)); er(sched_setscheduler(me, SCHED_FIFO, &sp));
    sp.sched_priority = 32; er(sched_setscheduler(me, SCHED_RR, &sp));
    sp.sched_priority = 33; er(sched_setscheduler(me, SCHED_RR, &sp)); pd(sched_getscheduler(0) == SCHED_OTHER); eol();

    t.tv_sec = 9; t.tv_nsec = 9; er(sched_rr_get_interval(0, &t)); pd((int)t.tv_sec); pd((int)t.tv_nsec);
    t.tv_sec = 9; er(sched_rr_get_interval(me + 1, &t)); pd((int)t.tv_sec); pd(errno); eol();

    F(int (*p)(int), sched_get_priority_max);
    F(int (*p)(int), sched_get_priority_min);
    F(int (*p)(pid_t, struct sched_param *), sched_getparam);
    F(int (*p)(pid_t), sched_getscheduler);
    F(int (*p)(pid_t, struct timespec *), sched_rr_get_interval);
    F(int (*p)(pid_t, const struct sched_param *), sched_setparam);
    F(int (*p)(pid_t, int, const struct sched_param *), sched_setscheduler);
    F(int (*p)(void), sched_yield);
    pd(n); eol();
    return 0;
}
