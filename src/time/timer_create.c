/* timer_create: makes a timer on clockid, disarmed, its id into *timerid (POSIX.1-2024
   timer_create, README.md § Time zone, getdate and timers). clockid is CLOCK_REALTIME,
   CLOCK_MONOTONIC or CLOCK_PROCESS_CPUTIME_ID. *evp says how an expiry is told: SIGEV_SIGNAL sends
   sigev_signo with sigev_value, SIGEV_NONE tells nothing; a null evp is SIGEV_SIGNAL with SIGALRM
   and the timer's id as the value's sival_int. TIMER_MAX timers may exist at once. It answers 0, or
   -1 with *timerid untouched: errno EINVAL for a clock that is none of the three or that the target
   cannot read, a sigev_notify none of the three and a sigev_signo that is no signal's; EAGAIN once
   TIMER_MAX timers exist, and for SIGEV_THREAD, whose thread the one thread cannot start (as
   pthread_create answers). */
#include <errno.h>
#include <string.h>
#include <time.h>
#include "__signal.h"
#include "__time.h"
#include "__timer.h"

int timer_create(clockid_t clockid, struct sigevent *restrict evp, timer_t *restrict timerid)
{
    struct __yalibc_timer *t;
    struct timespec now;
    int i;

    if ((clockid != CLOCK_REALTIME && clockid != CLOCK_MONOTONIC && clockid != CLOCK_PROCESS_CPUTIME_ID)
        || __yalibc_clock(clockid, &now) != 0) {
        errno = EINVAL;
        return -1;
    }
    if (evp) {
        if (evp->sigev_notify == SIGEV_THREAD) {
            errno = EAGAIN;
            return -1;
        }
        if ((evp->sigev_notify != SIGEV_SIGNAL && evp->sigev_notify != SIGEV_NONE)
            || (evp->sigev_notify == SIGEV_SIGNAL && !__YALIBC_IS_SIGNAL(evp->sigev_signo))) {
            errno = EINVAL;
            return -1;
        }
    }
    for (i = 0; i < TIMER_MAX && __yalibc_timers[i].used; i++)
        ;
    if (i == TIMER_MAX) {
        errno = EAGAIN;
        return -1;
    }
    t = &__yalibc_timers[i];
    memset(t, 0, sizeof *t);
    t->used = 1;
    t->clock = clockid;
    if (evp) {
        t->notify = (signed char)evp->sigev_notify;
        t->signo = evp->sigev_signo;
        t->value = evp->sigev_value;
    } else {
        t->notify = SIGEV_SIGNAL;
        t->signo = SIGALRM;
        t->value.sival_int = i + 1;
    }
    *timerid = i + 1;
    __yalibc_timer_install();
    return 0;
}
