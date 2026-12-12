/* timer_delete: deletes the timer timerid (POSIX.1-2024 timer_delete, docs/libc.md § Time zone,
   getdate and timers). timer_create makes no timer, so timerid is the id of none: -1, errno
   EINVAL. */
#include <errno.h>
#include <time.h>

int timer_delete(timer_t timerid)
{
    (void)timerid;
    errno = EINVAL;
    return -1;
}
