/* pthread_rwlock_unlock: releases a lock the thread holds on *rwlock and answers 0 (POSIX.1-2024):
   the write lock, or one of its read locks, the lock free once the last is released. A lock nobody
   holds, which POSIX leaves undefined, answers EPERM, as pthread_mutex_unlock does. */
#include <errno.h>
#include <pthread.h>

int pthread_rwlock_unlock(pthread_rwlock_t *rwlock)
{
    if (rwlock->__writer)
        rwlock->__writer = 0;
    else if (rwlock->__readers)
        rwlock->__readers--;
    else
        return EPERM;
    return 0;
}
