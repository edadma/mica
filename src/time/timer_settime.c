/* timer_settime: arms the timer timerid from *value, or disarms it where value->it_value is 0, what
   timer_gettime would have answered before into *ovalue where ovalue is not null (POSIX.1-2024
   timer_settime, README.md § Time zone, getdate and timers). With TIMER_ABSTIME in flags it_value
   is the reading of the timer's clock at which it expires, else the interval from its reading now;
   a time already passed expires at once, told at the next wait. it_interval is the period after
   each expiry, 0 for one expiry; a disarmed timer's is 0. Answers 0, or -1 with errno EINVAL where
   timerid is no timer's, flags has a bit other than TIMER_ABSTIME, or, arming, either time has a
   negative tv_sec or a tv_nsec outside [0, 1e9). A time past the largest time_t ends there. */
#include <errno.h>
#include <time.h>
#include "__timer.h"

static int bad(const struct timespec *t)
{
    return t->tv_sec < 0 || t->tv_nsec < 0 || t->tv_nsec >= 1000000000L;
}

int timer_settime(timer_t timerid, int flags, const struct itimerspec *restrict value,
                  struct itimerspec *restrict ovalue)
{
    struct __yalibc_timer *t = __yalibc_timer_find(timerid);
    struct timespec now;
    int arm, carry;

    if (!t)
        return -1;
    arm = value->it_value.tv_sec != 0 || value->it_value.tv_nsec != 0;
    if ((flags & ~TIMER_ABSTIME) || (arm && (bad(&value->it_value) || bad(&value->it_interval)))) {
        errno = EINVAL;
        return -1;
    }
    __yalibc_timer_advance(t, &now);
    if (ovalue)
        __yalibc_timer_get(t, &now, ovalue);
    t->armed = (unsigned char)arm;
    if (!arm) {
        t->interval.tv_sec = 0;
        t->interval.tv_nsec = 0;
        return 0;
    }
    t->interval = value->it_interval;
    if (flags & TIMER_ABSTIME) {
        t->next = value->it_value;
        return 0;
    }
    now.tv_nsec += value->it_value.tv_nsec;
    carry = now.tv_nsec >= 1000000000L;
    if (carry)
        now.tv_nsec -= 1000000000L;
    if (now.tv_sec > (time_t)(~0ULL >> 1) - value->it_value.tv_sec - carry) {
        now.tv_sec = (time_t)(~0ULL >> 1);
        now.tv_nsec = 999999999L;
    } else
        now.tv_sec += value->it_value.tv_sec + carry;
    t->next = now;
    return 0;
}
