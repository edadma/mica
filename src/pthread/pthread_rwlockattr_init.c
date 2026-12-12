/* pthread_rwlockattr_init: makes *attr the default read-write lock attributes and answers 0
   (POSIX.1-2024): PTHREAD_PROCESS_PRIVATE. */
#include <pthread.h>

int pthread_rwlockattr_init(pthread_rwlockattr_t *attr)
{
    attr->__pshared = PTHREAD_PROCESS_PRIVATE;
    return 0;
}
