/* mtx_timedlock: locks *mtx, a mutex of a type with mtx_timed, or gives up once the TIME_UTC-based
   calendar time *ts has passed (C11 §7.26.4.4). Unlocked, or recursive and held by its thread, it is
   locked as mtx_trylock locks it, *ts not read. Held and not recursive, it can never be unlocked, the
   holder being the only thread, which waits: the wait is clock_nanosleep's on CLOCK_REALTIME until
   *ts, which returns at once for a time already passed, and then the answer is thrd_timedout. A type
   without mtx_timed, which C does not allow (§7.26.4.4p2), answers thrd_error, nothing done, as does
   a *ts clock_nanosleep refuses (tv_nsec outside [0, 1e9), a negative tv_sec), after no wait. */
#include <threads.h>

int mtx_timedlock(mtx_t *restrict mtx, const struct timespec *restrict ts)
{
    int r;

    if (!(mtx->__type & mtx_timed))
        return thrd_error;
    r = mtx_trylock(mtx);
    if (r != thrd_busy)
        return r;
    return clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, ts, 0) ? thrd_error : thrd_timedout;
}
