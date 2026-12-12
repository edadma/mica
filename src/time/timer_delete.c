/* timer_delete: deletes the timer timerid, disarming it first (POSIX.1-2024 timer_delete, README.md
   § Time zone, getdate and timers); its id may then be another timer's. A signal it sent that is
   still pending stays pending, as an ordinary sending of its number. Answers 0, or -1 with errno
   EINVAL where timerid is no timer's. */
#include <string.h>
#include <time.h>
#include "__timer.h"

int timer_delete(timer_t timerid)
{
    struct __yalibc_timer *t = __yalibc_timer_find(timerid);

    if (!t)
        return -1;
    memset(t, 0, sizeof *t);
    return 0;
}
