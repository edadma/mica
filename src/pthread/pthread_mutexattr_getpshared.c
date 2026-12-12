/* pthread_mutexattr_getpshared: stores in *pshared whether *attr's mutexes may be shared between
   processes and answers 0 (POSIX.1-2024). */
#include <pthread.h>

int pthread_mutexattr_getpshared(const pthread_mutexattr_t *restrict attr, int *restrict pshared)
{
    *pshared = attr->__pshared;
    return 0;
}
