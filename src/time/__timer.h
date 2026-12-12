/* What the timer functions share (__yalibc_timers' member, README.md § Time zone, getdate and
   timers): the table of TIMER_MAX timers, a timer's expiries as its clock reads them, and the way
   they reach the waits of signal.h, which tell a timer's expiry as they send alarm's SIGALRM. */
#ifndef __YALIBC_TIMER_H
#define __YALIBC_TIMER_H

#include <limits.h>
#include <signal.h>
#include <time.h>

/* A timer: in use where used is 1. Armed where armed is 1, its next expiry at the time next on
   clock (absolute) and its period interval (0 for one expiry). due counts the expiries its clock
   has passed whose notification no wait has made yet; pending is 1 while the signal it sent is
   still pending, extra counting the expiries since; overrun is what timer_getoverrun answers. */
struct __yalibc_timer {
    unsigned char used, armed, pending;
    signed char notify;
    int signo;
    clockid_t clock;
    union sigval value;
    struct timespec next, interval;
    unsigned long due, extra;
    int overrun;
};

extern struct __yalibc_timer __yalibc_timers[TIMER_MAX];

/* The timer of id timerid, or a null pointer, errno EINVAL, where timerid is no timer's. A timer's
   id is its place in the table plus 1. */
struct __yalibc_timer *__yalibc_timer_find(timer_t timerid);

/* Reads t's clock into *now (0 where the clock cannot be read) and, where t is armed and *now is
   its expiry or later, counts the expiries passed into due (a SIGEV_SIGNAL timer's) and moves next
   past *now by whole periods, or disarms a timer of one expiry. */
void __yalibc_timer_advance(struct __yalibc_timer *t, struct timespec *now);

/* What timer_gettime answers of t, from the reading now that __yalibc_timer_advance just took. */
void __yalibc_timer_get(const struct __yalibc_timer *t, const struct timespec *now, struct itimerspec *value);

/* Makes signal.h's waits and the taking of a signal look at the timers (timer_create calls it). */
void __yalibc_timer_install(void);

#endif
