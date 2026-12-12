/* timer_settime: arms or disarms the timer timerid from *value, what it held into *ovalue
   (POSIX.1-2024 timer_settime, docs/libc.md § Time zone, getdate and timers). timer_create makes no
   timer, so timerid is the id of none: -1, errno EINVAL, *ovalue untouched. */
#include <errno.h>
#include <time.h>

int timer_settime(timer_t timerid, int flags, const struct itimerspec *restrict value,
                  struct itimerspec *restrict ovalue)
{
    (void)timerid;
    (void)flags;
    (void)value;
    (void)ovalue;
    errno = EINVAL;
    return -1;
}
