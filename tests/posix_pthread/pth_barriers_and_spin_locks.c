// Barriers, their attributes, and spin locks. The attributes start process-private and take
// process-shared, a value that is neither answering EINVAL. A barrier of count 0 cannot be made. One
// of count 1 lets the thread through as the serial thread, each time it waits. One of count 2 can
// never fill: waiting at it answers EDEADLK at once, each time, nobody left waiting. A spin lock is
// locked once: a second try answers EBUSY and a second lock EDEADLK, a locked one is EBUSY to destroy
// and an unlocked one EPERM to unlock. errno is left alone.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
int main(void) {
    pthread_barrierattr_t ba;
    pthread_barrier_t b;
    pthread_spinlock_t s;
    int sh = 99;

    errno = 0;
    en(pthread_barrierattr_init(&ba)); en(pthread_barrierattr_getpshared(&ba, &sh)); pd(sh == PTHREAD_PROCESS_PRIVATE);
    en(pthread_barrierattr_setpshared(&ba, 7)); en(pthread_barrierattr_setpshared(&ba, PTHREAD_PROCESS_SHARED));
    pthread_barrierattr_getpshared(&ba, &sh); pd(sh == PTHREAD_PROCESS_SHARED); eol();

    en(pthread_barrier_init(&b, &ba, 0)); en(pthread_barrier_init(&b, NULL, 1));
    pd(pthread_barrier_wait(&b) == PTHREAD_BARRIER_SERIAL_THREAD);
    pd(pthread_barrier_wait(&b) == PTHREAD_BARRIER_SERIAL_THREAD);
    en(pthread_barrier_destroy(&b)); eol();

    en(pthread_barrier_init(&b, &ba, 2)); en(pthread_barrier_wait(&b)); en(pthread_barrier_wait(&b)); pu(b.__waiting);
    en(pthread_barrier_destroy(&b)); en(pthread_barrierattr_destroy(&ba)); eol();

    en(pthread_spin_init(&s, PTHREAD_PROCESS_PRIVATE)); en(pthread_spin_unlock(&s)); en(pthread_spin_lock(&s));
    en(pthread_spin_trylock(&s)); en(pthread_spin_lock(&s)); en(pthread_spin_destroy(&s)); en(pthread_spin_unlock(&s));
    en(pthread_spin_trylock(&s)); en(pthread_spin_unlock(&s)); en(pthread_spin_init(&s, PTHREAD_PROCESS_SHARED));
    en(pthread_spin_destroy(&s)); pd(errno); eol();
    return 0;
}
