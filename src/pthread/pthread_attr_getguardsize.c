/* pthread_attr_getguardsize: stores *attr's guard size in *guardsize and answers 0 (POSIX.1-2024):
   the size as it was set, not rounded. */
#include <pthread.h>

int pthread_attr_getguardsize(const pthread_attr_t *restrict attr, size_t *restrict guardsize)
{
    *guardsize = attr->__guard;
    return 0;
}
