/* clock_settime: sets clock_id to *tp (POSIX.1-2024 clock_settime, docs/libc.md § Time zone, getdate
   and timers). No system stub sets a clock, so it answers -1 each time: errno EINVAL for a clock id
   that is none of time.h's or is CLOCK_MONOTONIC, which no call may set, and for a tv_nsec outside
   [0, 1e9); else EPERM, the process having no privilege to set the clock. */
#include <errno.h>
#include <time.h>

int clock_settime(clockid_t clock_id, const struct timespec *tp)
{
    if ((clock_id != CLOCK_REALTIME && clock_id != CLOCK_PROCESS_CPUTIME_ID)
        || tp->tv_nsec < 0 || tp->tv_nsec >= 1000000000L)
        errno = EINVAL;
    else
        errno = EPERM;
    return -1;
}
