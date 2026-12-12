/* timer_gettime: the time to the timer timerid's expiry and its period, into *value (POSIX.1-2024
   timer_gettime, docs/libc.md § Time zone, getdate and timers). timer_create makes no timer, so
   timerid is the id of none: -1, errno EINVAL, *value untouched. */
#include <errno.h>
#include <time.h>

int timer_gettime(timer_t timerid, struct itimerspec *value)
{
    (void)timerid;
    (void)value;
    errno = EINVAL;
    return -1;
}
