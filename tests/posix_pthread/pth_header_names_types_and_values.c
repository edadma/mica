// pthread.h alone gives its types, sched.h's struct sched_param and policies, time.h's struct
// timespec and clocks, and its constants: the cancelability states and types, the detach states, the
// scheduling inheritance, the scopes, the process-shared values, the mutex types, robustness and
// protocols (each set distinct), PTHREAD_BARRIER_SERIAL_THREAD, PTHREAD_CANCELED (no object's
// address), PTHREAD_NULL (no thread's id) and the initializers, which make an unlocked default
// mutex, a condition variable on CLOCK_REALTIME, a read-write lock nobody holds and a once control
// not yet used.
#include <pthread.h>
static pthread_mutex_t sm = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t sc = PTHREAD_COND_INITIALIZER;
static pthread_rwlock_t sr = PTHREAD_RWLOCK_INITIALIZER;
static pthread_once_t so = PTHREAD_ONCE_INIT;
static size_t types(void) {
    struct timespec ts;
    clockid_t c = CLOCK_MONOTONIC;
    ts.tv_sec = 0; ts.tv_nsec = c;
    return (sizeof(pthread_t) && sizeof(pthread_attr_t) && sizeof(pthread_barrier_t) && sizeof(pthread_barrierattr_t) &&
        sizeof(pthread_cond_t) && sizeof(pthread_condattr_t) && sizeof(pthread_key_t) && sizeof(pthread_mutex_t) &&
        sizeof(pthread_mutexattr_t) && sizeof(pthread_once_t) && sizeof(pthread_rwlock_t) && sizeof(pthread_rwlockattr_t) &&
        sizeof(pthread_spinlock_t)) + (size_t)ts.tv_nsec;
}
#include "test.h"
#include "pthread_prelude.h"
int main(void) {
    struct sched_param sp;

    pu(types()); eol();
    pd(PTHREAD_CANCEL_ENABLE); pd(PTHREAD_CANCEL_DISABLE); pd(PTHREAD_CANCEL_DEFERRED); pd(PTHREAD_CANCEL_ASYNCHRONOUS); eol();
    pd(PTHREAD_CREATE_JOINABLE); pd(PTHREAD_CREATE_DETACHED); pd(PTHREAD_INHERIT_SCHED); pd(PTHREAD_EXPLICIT_SCHED);
    pd(PTHREAD_SCOPE_SYSTEM); pd(PTHREAD_SCOPE_PROCESS); pd(PTHREAD_PROCESS_PRIVATE); pd(PTHREAD_PROCESS_SHARED); eol();
    pd(PTHREAD_MUTEX_DEFAULT); pd(PTHREAD_MUTEX_NORMAL); pd(PTHREAD_MUTEX_ERRORCHECK); pd(PTHREAD_MUTEX_RECURSIVE);
    pd(PTHREAD_MUTEX_STALLED); pd(PTHREAD_MUTEX_ROBUST); pd(PTHREAD_PRIO_NONE); pd(PTHREAD_PRIO_INHERIT);
    pd(PTHREAD_PRIO_PROTECT); eol();
    pd(PTHREAD_BARRIER_SERIAL_THREAD); pd(PTHREAD_CANCELED == (void *)-1); pd(PTHREAD_CANCELED != NULL);
    pu(PTHREAD_NULL); pd(pthread_equal(PTHREAD_NULL, pthread_self())); pd(so); eol();
    sp.sched_priority = 3; pd(SCHED_OTHER); pd(SCHED_FIFO); pd(SCHED_RR); pd(sp.sched_priority); eol();
    pd(sm.__type); pd(sm.__robust); pd(sm.__protocol); pu(sm.__count); pu(sm.__owner); pd(sc.__clock == CLOCK_REALTIME);
    pu(sr.__readers); pd(sr.__writer); eol();
    en(pthread_mutex_lock(&sm)); pu(sm.__count); en(pthread_mutex_unlock(&sm)); pu(sm.__owner); eol();
    return 0;
}
