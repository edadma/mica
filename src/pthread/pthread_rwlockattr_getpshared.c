/* pthread_rwlockattr_getpshared: stores in *pshared whether *attr's read-write locks may be shared
   between processes, and answers 0 (POSIX.1-2024). */
#include <pthread.h>

int pthread_rwlockattr_getpshared(const pthread_rwlockattr_t *restrict attr, int *restrict pshared)
{
    *pshared = attr->__pshared;
    return 0;
}
