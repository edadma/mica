/* __yalibc_sig_wait: the wait of pause, sigsuspend, sigwait, sigwaitinfo and sigtimedwait, and
   alarm's state (README.md § Porting). No event arrives while a program computes, so alarm's
   SIGALRM is sent only here, where the library waits: with an alarm set whose time is *until's or
   earlier (or until null) it waits for that time on CLOCK_MONOTONIC, unsets the alarm, sends
   SIGALRM and answers 1; otherwise it waits for *until and answers 0. With no alarm and until null
   nothing can ever end the wait — no other process, no terminal's key exists to send a signal — and
   it never returns. A program that makes a timer hands the whole wait to the timers' own
   (__yalibc_sig_timer_wait), which tells their expiries beside alarm's; one that makes none links
   nothing of theirs. */
#include <signal.h>
#include <time.h>
#include "__signal.h"

int __yalibc_alarm_on;
struct timespec __yalibc_alarm_time;
int (*__yalibc_sig_timer_wait)(const struct timespec *until);

static const union sigval no_value;

int __yalibc_sig_wait(const struct timespec *until)
{
    int alarm;

    if (__yalibc_sig_timer_wait)
        return __yalibc_sig_timer_wait(until);
    alarm = __yalibc_alarm_on
        && (!until || __yalibc_alarm_time.tv_sec < until->tv_sec
            || (__yalibc_alarm_time.tv_sec == until->tv_sec && __yalibc_alarm_time.tv_nsec <= until->tv_nsec));
    if (alarm)
        until = &__yalibc_alarm_time;
    if (!until)
        for (;;)
            ;
    clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, until, 0);
    if (alarm) {
        __yalibc_alarm_on = 0;
        __yalibc_sig_send(SIGALRM, SI_USER, no_value);
    }
    return alarm;
}
