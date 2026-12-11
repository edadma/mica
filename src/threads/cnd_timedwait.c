/* cnd_timedwait: unlocks *mtx, waits until *cond is signalled or the TIME_UTC-based calendar time *ts
   has passed, and locks *mtx again (C11 §7.26.3.5). Only another thread could signal it and there is
   none, so the wait always ends at *ts: clock_nanosleep's on CLOCK_REALTIME, which returns at once for
   a time already passed. *mtx is unlocked for the wait however many times its thread holds it, and
   then held as many times again. Answers thrd_timedout; thrd_error, *mtx as it was, for a *mtx not
   locked, which C does not allow (§7.26.3.5p2), or for a *ts clock_nanosleep refuses (tv_nsec outside
   [0, 1e9), a negative tv_sec). */
#include <threads.h>

int cnd_timedwait(cnd_t *restrict cond, mtx_t *restrict mtx, const struct timespec *restrict ts)
{
    unsigned int held = mtx->__count;
    int e;

    (void)cond;
    if (!held)
        return thrd_error;
    mtx->__count = 0;
    e = clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, ts, 0);
    mtx->__count = held;
    return e ? thrd_error : thrd_timedout;
}
