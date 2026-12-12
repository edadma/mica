/* pthread_attr_getstacksize: stores *attr's stack size in *stacksize and answers 0
   (POSIX.1-2024). */
#include <pthread.h>

int pthread_attr_getstacksize(const pthread_attr_t *restrict attr, size_t *restrict stacksize)
{
    *stacksize = attr->__stacksize;
    return 0;
}
