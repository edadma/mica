/* timer_gettime: the time to the timer timerid's next expiry, as its clock reads it now, and its
   period, into *value (POSIX.1-2024 timer_gettime, README.md § Time zone, getdate and timers);
   it_value is 0 for a disarmed timer. An expiry its clock has passed counts as passed here, so a
   periodic timer shows the time to the next one, and the notification of what passed is made at the
   next wait. Answers 0, or -1 with errno EINVAL where timerid is no timer's. */
#include <time.h>
#include "__timer.h"

int timer_gettime(timer_t timerid, struct itimerspec *value)
{
    struct __yalibc_timer *t = __yalibc_timer_find(timerid);
    struct timespec now;

    if (!t)
        return -1;
    __yalibc_timer_advance(t, &now);
    __yalibc_timer_get(t, &now, value);
    return 0;
}
