/* pthread_attr_getinheritsched: stores *attr's scheduling inheritance in *inheritsched and answers 0
   (POSIX.1-2024). */
#include <pthread.h>

int pthread_attr_getinheritsched(const pthread_attr_t *restrict attr, int *restrict inheritsched)
{
    *inheritsched = attr->__inherit;
    return 0;
}
