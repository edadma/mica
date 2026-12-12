/* timer_getoverrun: the expiries of the timer timerid that told nothing (POSIX.1-2024
   timer_getoverrun, docs/libc.md § Time zone, getdate and timers). timer_create makes no timer, so
   timerid is the id of none: -1, errno EINVAL. */
#include <errno.h>
#include <time.h>

int timer_getoverrun(timer_t timerid)
{
    (void)timerid;
    errno = EINVAL;
    return -1;
}
