/* pthread_attr_getscope: stores *attr's contention scope in *contentionscope and answers 0
   (POSIX.1-2024): PTHREAD_SCOPE_SYSTEM, the only one an object can hold. */
#include <pthread.h>

int pthread_attr_getscope(const pthread_attr_t *restrict attr, int *restrict contentionscope)
{
    *contentionscope = attr->__scope;
    return 0;
}
