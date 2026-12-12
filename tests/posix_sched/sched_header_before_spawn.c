// sched.h alone gives struct sched_param, the three policies with different values, pid_t and struct
// timespec; spawn.h and pthread.h included after it, and sched.h again, define nothing twice.
#include <sched.h>
#include <spawn.h>
#include <pthread.h>
#include <sched.h>
#include "test.h"
#include "pthread_prelude.h"
int main(void) {
    struct sched_param sp;
    struct timespec t;
    pid_t p = 0;

    sp.sched_priority = 3; t.tv_sec = 0; t.tv_nsec = 4;
    pd(SCHED_OTHER != SCHED_FIFO && SCHED_FIFO != SCHED_RR && SCHED_RR != SCHED_OTHER);
    pd(sp.sched_priority); pd((int)t.tv_nsec); pd((int)p); en(0); eol();
    return 0;
}
