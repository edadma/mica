/* pthread_attr_setstacksize: sets *attr's stack size to stacksize and answers 0 (POSIX.1-2024).
   PTHREAD_STACK_MIN is 0, so every size is valid. */
#include <pthread.h>

int pthread_attr_setstacksize(pthread_attr_t *attr, size_t stacksize)
{
    attr->__stacksize = stacksize;
    return 0;
}
