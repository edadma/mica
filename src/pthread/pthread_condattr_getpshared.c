/* pthread_condattr_getpshared: stores in *pshared whether *attr's condition variables may be shared
   between processes, and answers 0 (POSIX.1-2024). */
#include <pthread.h>

int pthread_condattr_getpshared(const pthread_condattr_t *restrict attr, int *restrict pshared)
{
    *pshared = attr->__pshared;
    return 0;
}
