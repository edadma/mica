/* pthread_attr_getstack: stores *attr's stack address in *stackaddr and its stack size in
   *stacksize, and answers 0 (POSIX.1-2024). */
#include <pthread.h>

int pthread_attr_getstack(const pthread_attr_t *restrict attr, void **restrict stackaddr, size_t *restrict stacksize)
{
    *stackaddr = attr->__stackaddr;
    *stacksize = attr->__stacksize;
    return 0;
}
