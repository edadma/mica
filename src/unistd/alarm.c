/* alarm: sets the time SIGALRM is to be sent, seconds from now on CLOCK_MONOTONIC, in place of any
   set before, or with seconds 0 sets none; it answers the whole seconds that were left of the one
   set before, rounded up and at least 1, or 0 when none was (POSIX.1-2024). Nothing interrupts a
   program that computes, so the signal is sent where the library waits and nowhere else: in pause,
   sigsuspend, sigwait, sigwaitinfo and sigtimedwait (README.md § Porting), and ppoll and pselect,
   beside the timers' expiries. sleep and nanosleep do not look at it. With a clock that cannot be read the time is taken as 0. */
#include <unistd.h>
#include <time.h>
#include "__signal.h"

unsigned alarm(unsigned seconds)
{
    struct timespec now;
    unsigned left = 0;

    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
        now.tv_sec = 0;
        now.tv_nsec = 0;
    }
    if (__yalibc_alarm_on) {
        time_t d = __yalibc_alarm_time.tv_sec - now.tv_sec;

        if (__yalibc_alarm_time.tv_nsec > now.tv_nsec)
            d++;
        left = d < 1 ? 1 : (unsigned)d;
    }
    __yalibc_alarm_on = seconds != 0;
    __yalibc_alarm_time.tv_sec = now.tv_sec + seconds;
    __yalibc_alarm_time.tv_nsec = now.tv_nsec;
    return left;
}
