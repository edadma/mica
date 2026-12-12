/* pthread_rwlock_trywrlock: takes the write lock on *rwlock if nobody holds the lock, and answers 0
   (POSIX.1-2024); a lock held for reading or writing answers EBUSY. */
#include <errno.h>
#include <pthread.h>

int pthread_rwlock_trywrlock(pthread_rwlock_t *rwlock)
{
    if (rwlock->__readers || rwlock->__writer)
        return EBUSY;
    rwlock->__writer = 1;
    return 0;
}
