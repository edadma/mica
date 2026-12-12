/* pthread_rwlock_tryrdlock: takes a read lock on *rwlock if none must be waited for, and answers 0
   (POSIX.1-2024). A lock held for writing answers EBUSY; one whose read locks are as many as an
   unsigned int counts answers EAGAIN. The thread may hold any number of read locks, each unlocked
   once. */
#include <errno.h>
#include <limits.h>
#include <pthread.h>

int pthread_rwlock_tryrdlock(pthread_rwlock_t *rwlock)
{
    if (rwlock->__writer)
        return EBUSY;
    if (rwlock->__readers == UINT_MAX)
        return EAGAIN;
    rwlock->__readers++;
    return 0;
}
