// A normal mutex its thread holds could only be unlocked by that thread, the only one there is: a
// second pthread_mutex_lock answers EDEADLK at once, as POSIX allows of a deadlock that is detected,
// and does not wait. The mutex is still held once, by the thread: one unlock frees it and a second
// is EPERM. pthread_mutex_setprioceiling, which locks the mutex, answers the same of one held.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
int main(void) {
    pthread_mutexattr_t ma;
    pthread_mutex_t m;
    int o = 9;

    errno = 0;
    pthread_mutexattr_init(&ma); pthread_mutexattr_settype(&ma, PTHREAD_MUTEX_NORMAL);
    pthread_mutexattr_setprotocol(&ma, PTHREAD_PRIO_PROTECT); pthread_mutex_init(&m, &ma);
    en(pthread_mutex_lock(&m)); en(pthread_mutex_lock(&m)); en(pthread_mutex_lock(&m));
    pu(m.__count); pu(m.__owner); en(pthread_mutex_setprioceiling(&m, 5, &o)); pd(o);
    en(pthread_mutex_unlock(&m)); pu(m.__owner); en(pthread_mutex_unlock(&m)); pd(errno);
    eol();
    return 0;
}
