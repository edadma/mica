/* pthread_mutex_unlock: unlocks *mutex (POSIX.1-2024): the thread holds it once less, and it is
   unlocked when it is held no more; the answer is 0. A mutex that is not locked answers EPERM, the
   thread not owning it, whatever its type. */
#include <errno.h>
#include <pthread.h>

int pthread_mutex_unlock(pthread_mutex_t *mutex)
{
    if (!mutex->__owner)
        return EPERM;
    if (--mutex->__count == 0)
        mutex->__owner = 0;
    return 0;
}
