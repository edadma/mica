// Unnamed semaphores, the calendar clock starting at the .time and going on in whole seconds; each
// call prints what it returned and the errno it set, 0 for none. A value over SEM_VALUE_MAX cannot be
// made. sem_wait and sem_trywait take 1 from a value over 0; at 0 sem_trywait answers EAGAIN and
// sem_wait, which nobody could end, EDEADLK, the value still 0. A timed wait at 0 ends with
// ETIMEDOUT, at once for a time passed and after a wait for a later one (time() reading it after); a
// tv_nsec of 1000000000 and a clock that is neither CLOCK_REALTIME nor CLOCK_MONOTONIC answer EINVAL
// after no wait. sem_post adds 1, and a timed wait then takes it, the time and the clock not looked
// at. Posting a value of SEM_VALUE_MAX answers EOVERFLOW, the value kept.
#include <semaphore.h>
#include <limits.h>
#include "test.h"
#include "tm_prelude.h"
#include "pthread_prelude.h"
static struct timespec at(long long s, long ns) { struct timespec t; t.tv_sec = s; t.tv_nsec = ns; return t; }
static void er(int r) { pd(r); en(r ? errno : 0); errno = 0; }
int main(void) {
    struct timespec now, t;
    sem_t s;
    int v = 99;

    errno = 0;
    clock_gettime(CLOCK_REALTIME, &now);
    er(sem_init(&s, 0, (unsigned)SEM_VALUE_MAX + 1)); er(sem_init(&s, 1, 2)); er(sem_getvalue(&s, &v)); pd(v); eol();

    er(sem_wait(&s)); er(sem_trywait(&s)); sem_getvalue(&s, &v); pd(v);
    er(sem_trywait(&s)); er(sem_wait(&s)); sem_getvalue(&s, &v); pd(v); eol();

    t = at(now.tv_sec - 1, 0); er(sem_timedwait(&s, &t));
    t = at(now.tv_sec, 1000000000L); er(sem_timedwait(&s, &t));
    t = at(now.tv_sec + 2, 0); er(sem_timedwait(&s, &t)); pll(time(NULL)); eol();

    er(sem_clockwait(&s, 99, &t)); er(sem_clockwait(&s, CLOCK_PROCESS_CPUTIME_ID, &t));
    t = at(now.tv_sec + 3, 0); er(sem_clockwait(&s, CLOCK_REALTIME, &t)); pll(time(NULL));
    clock_gettime(CLOCK_MONOTONIC, &t); t.tv_sec -= 1; er(sem_clockwait(&s, CLOCK_MONOTONIC, &t)); eol();

    er(sem_post(&s)); er(sem_post(&s)); t = at(0, -1); er(sem_timedwait(&s, &t)); er(sem_clockwait(&s, 99, &t));
    sem_getvalue(&s, &v); pd(v); pll(time(NULL)); eol();

    er(sem_init(&s, 0, SEM_VALUE_MAX)); er(sem_post(&s)); sem_getvalue(&s, &v); pd(v == SEM_VALUE_MAX);
    er(sem_wait(&s)); er(sem_post(&s)); er(sem_destroy(&s)); pd(errno); eol();
    return 0;
}
