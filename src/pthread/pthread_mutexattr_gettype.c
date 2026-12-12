/* pthread_mutexattr_gettype: stores *attr's mutex type in *type and answers 0 (POSIX.1-2024). */
#include <pthread.h>

int pthread_mutexattr_gettype(const pthread_mutexattr_t *restrict attr, int *restrict type)
{
    *type = attr->__type;
    return 0;
}
