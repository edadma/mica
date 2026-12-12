/* pthread_attr_setstack: sets *attr's stack address to stackaddr and its stack size to stacksize,
   and answers 0 (POSIX.1-2024). PTHREAD_STACK_MIN is 0 and no address needs an alignment, so every
   pair is valid. */
#include <pthread.h>

int pthread_attr_setstack(pthread_attr_t *attr, void *stackaddr, size_t stacksize)
{
    attr->__stackaddr = stackaddr;
    attr->__stacksize = stacksize;
    return 0;
}
