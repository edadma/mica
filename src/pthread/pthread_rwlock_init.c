/* pthread_rwlock_init: makes *rwlock a read-write lock nobody holds and answers 0 (POSIX.1-2024).
   *attr's one attribute, whether the lock is shared between processes, changes nothing with one
   process and is not read. */
#include <pthread.h>

int pthread_rwlock_init(pthread_rwlock_t *restrict rwlock, const pthread_rwlockattr_t *restrict attr)
{
    (void)attr;
    rwlock->__readers = 0;
    rwlock->__writer = 0;
    return 0;
}
