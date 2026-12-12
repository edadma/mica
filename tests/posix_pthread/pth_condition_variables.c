// Condition variables and their attributes, the calendar clock starting at the .time and going on in
// whole seconds. The attributes start on CLOCK_REALTIME and process-private, and take CLOCK_MONOTONIC
// and process-shared; a processor-time clock, a clock that is none and a pshared that is neither
// value answer EINVAL, nothing set. A condition variable keeps its attributes' clock, CLOCK_REALTIME
// with none or from PTHREAD_COND_INITIALIZER; signalling and broadcasting one answer 0. Every wait on
// a mutex the thread does not hold answers EPERM. pthread_cond_wait, which nobody could end, answers
// EDEADLK at once. A timed wait ends with ETIMEDOUT, at once for a time passed and after a wait for a
// later one (time() reading it after), on the condition variable's clock or the one given; a tv_nsec
// of 1000000000 and a clock that is neither CLOCK_REALTIME nor CLOCK_MONOTONIC answer EINVAL after
// no wait. The mutex is held after as before, a recursive one as many times, and errno left alone.
#include <pthread.h>
#include "test.h"
#include "tm_prelude.h"
#include "pthread_prelude.h"
static struct timespec at(long long s, long ns) { struct timespec t; t.tv_sec = s; t.tv_nsec = ns; return t; }
int main(void) {
    struct timespec now, t;
    pthread_condattr_t ca;
    pthread_cond_t c, k = PTHREAD_COND_INITIALIZER;
    pthread_mutexattr_t ma;
    pthread_mutex_t m, r;
    clockid_t id = 99;
    int sh = 99;

    errno = 0;
    clock_gettime(CLOCK_REALTIME, &now);
    en(pthread_condattr_init(&ca)); en(pthread_condattr_getclock(&ca, &id)); pd(id == CLOCK_REALTIME);
    en(pthread_condattr_getpshared(&ca, &sh)); pd(sh == PTHREAD_PROCESS_PRIVATE); eol();

    en(pthread_condattr_setclock(&ca, CLOCK_PROCESS_CPUTIME_ID)); en(pthread_condattr_setclock(&ca, 99));
    en(pthread_condattr_setclock(&ca, CLOCK_MONOTONIC)); pthread_condattr_getclock(&ca, &id); pd(id == CLOCK_MONOTONIC);
    en(pthread_condattr_setpshared(&ca, 2)); en(pthread_condattr_setpshared(&ca, PTHREAD_PROCESS_SHARED));
    pthread_condattr_getpshared(&ca, &sh); pd(sh == PTHREAD_PROCESS_SHARED); eol();

    en(pthread_cond_init(&c, NULL)); pd(c.__clock == CLOCK_REALTIME); pd(k.__clock == CLOCK_REALTIME);
    en(pthread_cond_signal(&c)); en(pthread_cond_broadcast(&c));
    pthread_mutex_init(&m, NULL);
    en(pthread_cond_wait(&c, &m)); pthread_mutex_lock(&m); en(pthread_cond_wait(&c, &m)); pu(m.__count); eol();

    t = at(now.tv_sec + 100, 0); pthread_mutex_unlock(&m); en(pthread_cond_timedwait(&c, &m, &t)); pthread_mutex_lock(&m);
    t = at(now.tv_sec - 5, 0); en(pthread_cond_timedwait(&c, &m, &t));
    t = at(now.tv_sec, 1000000000L); en(pthread_cond_timedwait(&c, &m, &t));
    t = at(now.tv_sec + 2, 0); en(pthread_cond_timedwait(&c, &m, &t)); pll(time(NULL));
    pu(m.__count); pd(m.__owner == pthread_self()); eol();

    en(pthread_cond_clockwait(&c, &m, 99, &t)); en(pthread_cond_clockwait(&c, &m, CLOCK_PROCESS_CPUTIME_ID, &t));
    t = at(now.tv_sec + 3, 0); en(pthread_cond_clockwait(&c, &m, CLOCK_REALTIME, &t)); pll(time(NULL));
    clock_gettime(CLOCK_MONOTONIC, &t); t.tv_sec -= 1; en(pthread_cond_clockwait(&c, &m, CLOCK_MONOTONIC, &t)); eol();

    en(pthread_cond_init(&k, &ca)); pd(k.__clock == CLOCK_MONOTONIC);
    pthread_mutexattr_init(&ma); pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_RECURSIVE); pthread_mutex_init(&r, &ma);
    pthread_mutex_lock(&r); pthread_mutex_lock(&r);
    clock_gettime(CLOCK_MONOTONIC, &t); t.tv_sec -= 1; en(pthread_cond_timedwait(&k, &r, &t)); pu(r.__count);
    en(pthread_cond_destroy(&c)); en(pthread_cond_destroy(&k)); en(pthread_condattr_destroy(&ca)); pd(errno); eol();
    return 0;
}
