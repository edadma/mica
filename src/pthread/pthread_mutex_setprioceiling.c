/* pthread_mutex_setprioceiling: locks *mutex as pthread_mutex_lock does, sets its priority ceiling
   to prioceiling, unlocks it and answers 0, the ceiling it had stored in *old_ceiling where
   old_ceiling is not null (POSIX.1-2024). A mutex whose protocol is PTHREAD_PRIO_NONE, or a ceiling
   that is not one of SCHED_FIFO's priorities, 1 to 32, answers EINVAL; a mutex the lock fails on
   answers what the lock answered (EDEADLK for one the thread holds that is not recursive nor
   normal). Nothing is set or stored then. */
#include <errno.h>
#include "__pthread.h"

int pthread_mutex_setprioceiling(pthread_mutex_t *restrict mutex, int prioceiling, int *restrict old_ceiling)
{
    int r;

    if (mutex->__protocol == PTHREAD_PRIO_NONE || prioceiling < __YALIBC_PRIO_MIN || prioceiling > __YALIBC_PRIO_MAX)
        return EINVAL;
    r = pthread_mutex_lock(mutex);
    if (r != 0)
        return r;
    if (old_ceiling)
        *old_ceiling = mutex->__ceiling;
    mutex->__ceiling = prioceiling;
    pthread_mutex_unlock(mutex);
    return 0;
}
