/* pthread_mutex_trylock: locks *mutex if it can be locked at once (POSIX.1-2024). An unlocked mutex
   becomes the thread's, held once, and the answer is 0. A PTHREAD_MUTEX_RECURSIVE one the thread
   holds is held once more, 0, or answers EAGAIN where its count is at UINT_MAX. Any other held mutex
   answers EBUSY. */
#include <errno.h>
#include "__pthread.h"

int pthread_mutex_trylock(pthread_mutex_t *mutex)
{
    if (!mutex->__owner) {
        mutex->__owner = __YALIBC_THREAD;
        mutex->__count = 1;
        return 0;
    }
    if (mutex->__type != PTHREAD_MUTEX_RECURSIVE)
        return EBUSY;
    if (mutex->__count == UINT_MAX)
        return EAGAIN;
    mutex->__count++;
    return 0;
}
