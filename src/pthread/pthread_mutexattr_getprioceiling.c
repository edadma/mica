/* pthread_mutexattr_getprioceiling: stores *attr's priority ceiling in *prioceiling and answers 0
   (POSIX.1-2024). */
#include <pthread.h>

int pthread_mutexattr_getprioceiling(const pthread_mutexattr_t *restrict attr, int *restrict prioceiling)
{
    *prioceiling = attr->__ceiling;
    return 0;
}
