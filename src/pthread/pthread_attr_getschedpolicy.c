/* pthread_attr_getschedpolicy: stores *attr's scheduling policy in *policy and answers 0
   (POSIX.1-2024). */
#include <pthread.h>

int pthread_attr_getschedpolicy(const pthread_attr_t *restrict attr, int *restrict policy)
{
    *policy = attr->__policy;
    return 0;
}
