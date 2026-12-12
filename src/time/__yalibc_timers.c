/* __yalibc_timers: the timers' table and what the timer functions share (__timer.h, README.md
   § Time zone, getdate and timers). No event arrives while a program computes, so a timer's
   expiry is told where alarm's SIGALRM is sent, in the waits of signal.h (pause, sigsuspend,
   sigwait, sigwaitinfo, sigtimedwait, and ppoll and pselect through them): once a program has made
   a timer, __yalibc_sig_wait hands its wait to this member's, which waits through the port's
   __yalibc_wait_until for the first of alarm's time, each SIGEV_SIGNAL timer's next expiry and the
   caller's own deadline, and tells whichever has come.

   A timer keeps its expiry on its own clock. CLOCK_MONOTONIC's is waited for as it is;
   CLOCK_PROCESS_CPUTIME_ID's, the same cycles, as the monotonic time the same distance away.
   CLOCK_REALTIME reads whole seconds, so it reaches an expiry n seconds of its readings away after
   more than n - 1 seconds and at most n: the wait sleeps n - 1 seconds on CLOCK_MONOTONIC, and for
   the last second waits on CLOCK_REALTIME itself — unless something on the monotonic clock comes
   within that second, which it waits for first, looking again after it.

   A SIGEV_SIGNAL timer's expiries are counted as its clock passes them, by any timer call that
   reads it or by a wait; the wait tells them with one signal, si_code SI_TIMER and si_value the
   timer's sigev_value, and every expiry more is an overrun. While that signal stays pending (its
   number blocked) the timer sends no other: each expiry meanwhile is an overrun, and the count is
   latched, up to DELAYTIMER_MAX, when the signal is delivered or accepted, which is what
   timer_getoverrun answers. A SIGEV_NONE timer only counts its time. */
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <time.h>
#include "__signal.h"
#include "__time.h"
#include "__timer.h"

#define BILLION 1000000000L
#define TIME_MAX ((time_t)(~0ULL >> 1))

struct __yalibc_timer __yalibc_timers[TIMER_MAX];

static const union sigval no_value;

struct __yalibc_timer *__yalibc_timer_find(timer_t timerid)
{
    if (timerid < 1 || timerid > TIMER_MAX || !__yalibc_timers[timerid - 1].used) {
        errno = EINVAL;
        return 0;
    }
    return &__yalibc_timers[timerid - 1];
}

/* Whether *a is earlier than *b. */
static int before(const struct timespec *a, const struct timespec *b)
{
    return a->tv_sec < b->tv_sec || (a->tv_sec == b->tv_sec && a->tv_nsec < b->tv_nsec);
}

/* a + *b, both 0 or more; a sum past the largest time_t ends there. */
static struct timespec add(struct timespec a, const struct timespec *b)
{
    int carry;

    a.tv_nsec += b->tv_nsec;
    carry = a.tv_nsec >= BILLION;
    if (carry)
        a.tv_nsec -= BILLION;
    if (a.tv_sec > TIME_MAX - b->tv_sec - carry) {
        a.tv_sec = TIME_MAX;
        a.tv_nsec = BILLION - 1;
    } else
        a.tv_sec += b->tv_sec + carry;
    return a;
}

/* a - *b, where a is not earlier than *b. */
static struct timespec sub(struct timespec a, const struct timespec *b)
{
    a.tv_sec -= b->tv_sec;
    a.tv_nsec -= b->tv_nsec;
    if (a.tv_nsec < 0) {
        a.tv_nsec += BILLION;
        a.tv_sec--;
    }
    return a;
}

static unsigned long sum(unsigned long a, unsigned long b)
{
    return a > ULONG_MAX - b ? ULONG_MAX : a + b;
}

/* clock's reading into *now, 0 where the clock cannot be read. */
static void reading(clockid_t clock, struct timespec *now)
{
    if (__yalibc_clock(clock, now) != 0) {
        now->tv_sec = 0;
        now->tv_nsec = 0;
    }
}

void __yalibc_timer_advance(struct __yalibc_timer *t, struct timespec *now)
{
    unsigned long n = 1;

    reading(t->clock, now);
    if (!t->armed || before(now, &t->next))
        return;
    if (t->interval.tv_sec == 0 && t->interval.tv_nsec == 0)
        t->armed = 0;
    else {
        /* The whole periods in now - next, each step taking the largest period times a power of
           two that is left, so that a long time past costs a few dozen additions. */
        struct timespec left = sub(*now, &t->next);

        while (!before(&left, &t->interval)) {
            struct timespec m = t->interval, twice;
            unsigned long c = 1;

            for (;;) {
                twice = add(m, &m);
                if (before(&left, &twice) || twice.tv_sec == TIME_MAX)
                    break;
                m = twice;
                c = sum(c, c);
            }
            left = sub(left, &m);
            n = sum(n, c);
        }
        t->next = add(sub(*now, &left), &t->interval);
    }
    if (t->notify == SIGEV_SIGNAL)
        t->due = sum(t->due, n);
}

void __yalibc_timer_get(const struct __yalibc_timer *t, const struct timespec *now, struct itimerspec *value)
{
    value->it_interval = t->interval;
    if (t->armed)
        value->it_value = sub(t->next, now);
    else {
        value->it_value.tv_sec = 0;
        value->it_value.tv_nsec = 0;
    }
}

/* Tells t's expiries counted since it last told them: one signal, the rest overruns. */
static void tell(struct __yalibc_timer *t)
{
    unsigned long n = t->due;

    t->due = 0;
    if (t->pending) {
        t->extra = sum(t->extra, n);
        return;
    }
    if (__yalibc_sig_mask & __YALIBC_SIGBIT(t->signo)) {
        t->pending = 1;
        t->extra = n - 1;
    } else
        t->overrun = n - 1 > DELAYTIMER_MAX ? DELAYTIMER_MAX : (int)(n - 1);
    __yalibc_sig_send(t->signo, SI_TIMER, t->value);
}

static int take(int sig, int taking, int *code, union sigval *value)
{
    struct __yalibc_timer *first = 0;
    int i, more = 0;

    for (i = 0; i < TIMER_MAX; i++) {
        struct __yalibc_timer *t = &__yalibc_timers[i];

        if (t->used && t->pending && t->signo == sig) {
            if (first) {
                more = 1;
                break;
            }
            first = t;
        }
    }
    if (!first || !taking)
        return first != 0;
    first->pending = 0;
    first->overrun = first->extra > DELAYTIMER_MAX ? DELAYTIMER_MAX : (int)first->extra;
    first->extra = 0;
    *code = SI_TIMER;
    *value = first->value;
    return 1 + more;
}

static int timers_wait(const struct timespec *until)
{
    static const struct timespec second = { 1, 0 };

    for (;;) {
        struct timespec m, now, r, d = { 0, 0 }, rt = { 0, 0 };
        int have = 0, last = 0, i;

        reading(CLOCK_MONOTONIC, &m);
        if (__yalibc_alarm_on && !before(&m, &__yalibc_alarm_time)) {
            __yalibc_alarm_on = 0;
            __yalibc_sig_send(SIGALRM, SI_USER, no_value);
            return 1;
        }
        for (i = 0; i < TIMER_MAX; i++) {
            struct __yalibc_timer *t = &__yalibc_timers[i];

            if (!t->used)
                continue;
            __yalibc_timer_advance(t, &now);
            if (t->due) {
                tell(t);
                return 1;
            }
        }
        if (until) {
            if (!before(&m, until))
                return 0;
            d = *until;
            have = 1;
        }
        if (__yalibc_alarm_on && (!have || before(&__yalibc_alarm_time, &d))) {
            d = __yalibc_alarm_time;
            have = 1;
        }
        for (i = 0; i < TIMER_MAX; i++) {
            struct __yalibc_timer *t = &__yalibc_timers[i];
            struct timespec e;

            if (!t->used || !t->armed || t->notify != SIGEV_SIGNAL)
                continue;
            reading(t->clock, &now);
            if (!before(&now, &t->next))
                e = m;
            else {
                r = sub(t->next, &now);
                if (t->clock == CLOCK_REALTIME) {
                    if (r.tv_sec == 0 || (r.tv_sec == 1 && r.tv_nsec == 0)) {
                        if (!last || now.tv_sec + 1 < rt.tv_sec)
                            rt.tv_sec = now.tv_sec + 1;
                        last = 1;
                        continue;
                    }
                    if (r.tv_nsec == 0)
                        r.tv_sec--;
                    r.tv_nsec = 0;
                }
                e = add(m, &r);
            }
            if (!have || before(&e, &d)) {
                d = e;
                have = 1;
            }
        }
        if (last) {
            struct timespec soon = add(m, &second);

            if (!have || !before(&d, &soon)) {
                __yalibc_wait_until(CLOCK_REALTIME, &rt);
                continue;
            }
        }
        if (!have)
            for (;;)
                ;
        if (__yalibc_wait_until(CLOCK_MONOTONIC, &d) != 0 && until)
            return 0;
    }
}

void __yalibc_timer_install(void)
{
    __yalibc_sig_timer_wait = timers_wait;
    __yalibc_sig_timer_take = take;
}
