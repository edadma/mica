/* pthread_barrierattr_getpshared: stores in *pshared whether *attr's barriers may be shared between
   processes, and answers 0 (POSIX.1-2024). */
#include <pthread.h>

int pthread_barrierattr_getpshared(const pthread_barrierattr_t *restrict attr, int *restrict pshared)
{
    *pshared = attr->__pshared;
    return 0;
}
