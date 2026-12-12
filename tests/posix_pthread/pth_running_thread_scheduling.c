// The scheduling of the running thread, the concurrency level, pthread_atfork and
// pthread_getcpuclockid. The one thread runs under SCHED_OTHER at priority 0, and an id that is not
// its own answers ESRCH, nothing stored. Setting SCHED_OTHER at priority 0 answers 0; a policy that
// is none, and a priority that is not the policy's, EINVAL; SCHED_FIFO and SCHED_RR at a priority of
// theirs, 1 to 32, ENOTSUP. The only priority to set is 0. The concurrency level is 0 until one is
// set, and a negative one answers EINVAL, the level kept. pthread_atfork answers 0, with handlers or
// none, and fork, which fails, calls none. The thread's processor-time clock is the process's, which
// clock_gettime reads. errno is left alone.
#include <pthread.h>
#include <unistd.h>
#include "test.h"
#include "pthread_prelude.h"
static int calls;
static void h(void) { calls++; }
int main(void) {
    pthread_t me = pthread_self();
    struct sched_param sp;
    struct timespec t;
    clockid_t id = 99;
    int pol = 99;

    errno = 0;
    sp.sched_priority = 99;
    en(pthread_getschedparam(me, &pol, &sp)); pd(pol == SCHED_OTHER); pd(sp.sched_priority);
    pol = 99; sp.sched_priority = 99; en(pthread_getschedparam(2, &pol, &sp)); pd(pol); pd(sp.sched_priority); eol();

    sp.sched_priority = 0; en(pthread_setschedparam(me, SCHED_OTHER, &sp)); en(pthread_setschedparam(2, SCHED_OTHER, &sp));
    en(pthread_setschedparam(me, SCHED_FIFO, &sp)); en(pthread_setschedparam(me, 3, &sp));
    sp.sched_priority = 1; en(pthread_setschedparam(me, SCHED_OTHER, &sp)); en(pthread_setschedparam(me, SCHED_FIFO, &sp));
    sp.sched_priority = 32; en(pthread_setschedparam(me, SCHED_RR, &sp));
    sp.sched_priority = 33; en(pthread_setschedparam(me, SCHED_RR, &sp)); eol();

    en(pthread_setschedprio(me, 0)); en(pthread_setschedprio(me, 1)); en(pthread_setschedprio(me, -1));
    en(pthread_setschedprio(0, 0));
    pthread_getschedparam(me, &pol, &sp); pd(pol == SCHED_OTHER); pd(sp.sched_priority); eol();

    pd(pthread_getconcurrency()); en(pthread_setconcurrency(4)); pd(pthread_getconcurrency());
    en(pthread_setconcurrency(-1)); pd(pthread_getconcurrency());
    en(pthread_setconcurrency(0)); pd(pthread_getconcurrency()); eol();

    en(pthread_atfork(h, h, h)); en(pthread_atfork(NULL, NULL, NULL)); pd(fork() == -1); pd(calls); eol();
    errno = 0;

    en(pthread_getcpuclockid(me, &id)); pd(id == CLOCK_PROCESS_CPUTIME_ID); pd(clock_gettime(id, &t));
    id = 99; en(pthread_getcpuclockid(5, &id)); pd(id); pd(errno); eol();
    return 0;
}
