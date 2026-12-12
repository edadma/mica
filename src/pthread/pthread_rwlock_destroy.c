/* pthread_rwlock_destroy: destroys the read-write lock *rwlock and answers 0 (POSIX.1-2024); a lock
   held for reading or writing is not destroyed and answers EBUSY. The object holds nothing to
   release and is left as it was. */
#include <errno.h>
#include <pthread.h>

int pthread_rwlock_destroy(pthread_rwlock_t *rwlock)
{
    return rwlock->__readers || rwlock->__writer ? EBUSY : 0;
}
