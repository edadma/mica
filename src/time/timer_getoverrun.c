/* timer_getoverrun: the timer timerid's overrun count (POSIX.1-2024 timer_getoverrun, README.md
   § Time zone, getdate and timers): the expiries beyond the one its last signal told, counted until
   that signal was delivered or accepted, at most DELAYTIMER_MAX; 0 before any. Answers -1 with errno
   EINVAL where timerid is no timer's. */
#include <time.h>
#include "__timer.h"

int timer_getoverrun(timer_t timerid)
{
    struct __yalibc_timer *t = __yalibc_timer_find(timerid);

    return t ? t->overrun : -1;
}
