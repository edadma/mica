// pthread_mutex_timedlock and pthread_mutex_clocklock, the calendar clock starting at the .time and
// going on in whole seconds. A mutex that can be locked is locked, the time and the clock not looked
// at. A normal mutex its thread holds can never be unlocked: the wait ends with ETIMEDOUT, at once
// for a time passed, reached or before the Epoch, after a wait for a later one (time() reading it
// after), on CLOCK_REALTIME or CLOCK_MONOTONIC; a tv_nsec of 1000000000 or -1 and a clock that is
// neither of the two answer EINVAL after no wait. An error-checking or default mutex its thread holds
// answers EDEADLK and a recursive one is locked again, whatever the time and the clock. The mutex is
// held as before, and errno left alone.
#include <pthread.h>
#include "test.h"
#include "tm_prelude.h"
#include "pthread_prelude.h"
static struct timespec at(long long s, long ns) { struct timespec t; t.tv_sec = s; t.tv_nsec = ns; return t; }
int main(void) {
    struct timespec now, t, after;
    pthread_mutexattr_t ma;
    pthread_mutex_t m, d, r;

    errno = 0;
    clock_gettime(CLOCK_REALTIME, &now); pll(now.tv_sec); eol();
    pthread_mutexattr_init(&ma); pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_NORMAL); pthread_mutex_init(&m, &ma);
    t = at(0, -1); en(pthread_mutex_timedlock(&m, &t)); en(pthread_mutex_unlock(&m));
    en(pthread_mutex_clocklock(&m, 99, &t)); pu(m.__count); eol();

    t = at(now.tv_sec - 5, 0); en(pthread_mutex_timedlock(&m, &t));
    t = at(now.tv_sec, 0); en(pthread_mutex_timedlock(&m, &t));
    t = at(-1, 0); en(pthread_mutex_timedlock(&m, &t));
    t = at(0, 0); en(pthread_mutex_clocklock(&m, CLOCK_REALTIME, &t)); pu(m.__count); pll(time(NULL)); eol();

    t = at(now.tv_sec, 1000000000L); en(pthread_mutex_timedlock(&m, &t));
    t = at(now.tv_sec, -1); en(pthread_mutex_timedlock(&m, &t));
    t = at(now.tv_sec + 9, 0); en(pthread_mutex_clocklock(&m, CLOCK_PROCESS_CPUTIME_ID, &t));
    en(pthread_mutex_clocklock(&m, 99, &t)); en(pthread_mutex_clocklock(&m, -1, &t)); pll(time(NULL)); eol();

    t = at(now.tv_sec + 1, 0); en(pthread_mutex_timedlock(&m, &t)); pll(time(NULL));
    t = at(now.tv_sec + 2, 0); en(pthread_mutex_clocklock(&m, CLOCK_REALTIME, &t)); pll(time(NULL)); pu(m.__count); eol();

    pthread_mutex_init(&d, NULL); pthread_mutex_lock(&d);
    t = at(now.tv_sec + 100, 0); en(pthread_mutex_timedlock(&d, &t));
    t = at(0, -1); en(pthread_mutex_clocklock(&d, 99, &t)); pu(d.__count);
    pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_RECURSIVE); pthread_mutex_init(&r, &ma); pthread_mutex_lock(&r);
    en(pthread_mutex_timedlock(&r, &t)); en(pthread_mutex_clocklock(&r, 99, &t)); pu(r.__count); pll(time(NULL));
    pd(errno); eol();

    clock_gettime(CLOCK_MONOTONIC, &t); t.tv_sec += 1; en(pthread_mutex_clocklock(&m, CLOCK_MONOTONIC, &t));
    clock_gettime(CLOCK_MONOTONIC, &after);
    pd(after.tv_sec > t.tv_sec || (after.tv_sec == t.tv_sec && after.tv_nsec >= t.tv_nsec));
    t.tv_sec -= 1; en(pthread_mutex_clocklock(&m, CLOCK_MONOTONIC, &t)); pu(m.__count); pd(errno); eol();
    return 0;
}
