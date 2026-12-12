/* pthread_attr_setguardsize: sets *attr's guard size to guardsize and answers 0 (POSIX.1-2024). Every
   size is valid, 0 (no guard) among them. */
#include <pthread.h>

int pthread_attr_setguardsize(pthread_attr_t *attr, size_t guardsize)
{
    attr->__guard = guardsize;
    return 0;
}
