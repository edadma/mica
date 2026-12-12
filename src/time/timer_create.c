/* timer_create: a timer on clockid, its id into *timerid (POSIX.1-2024 timer_create, docs/libc.md
   § Time zone, getdate and timers). No event arrives while a program computes, so no timer could
   ever tell its expiry: the process may create none, and has always created all it may. It answers
   -1 each time, *timerid untouched: errno EINVAL for a clock id that is none of CLOCK_REALTIME,
   CLOCK_MONOTONIC and CLOCK_PROCESS_CPUTIME_ID, else EAGAIN. */
#include <errno.h>
#include <time.h>

int timer_create(clockid_t clockid, struct sigevent *restrict evp, timer_t *restrict timerid)
{
    (void)evp;
    (void)timerid;
    errno = clockid < CLOCK_REALTIME || clockid > CLOCK_PROCESS_CPUTIME_ID ? EINVAL : EAGAIN;
    return -1;
}
