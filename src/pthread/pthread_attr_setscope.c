/* pthread_attr_setscope: sets *attr's contention scope to contentionscope and answers 0
   (POSIX.1-2024). PTHREAD_SCOPE_SYSTEM is the scope there is; PTHREAD_SCOPE_PROCESS is a scope
   yalibc does not support, ENOTSUP, and any other value EINVAL, nothing set either way. */
#include <errno.h>
#include <pthread.h>

int pthread_attr_setscope(pthread_attr_t *attr, int contentionscope)
{
    if (contentionscope == PTHREAD_SCOPE_PROCESS)
        return ENOTSUP;
    if (contentionscope != PTHREAD_SCOPE_SYSTEM)
        return EINVAL;
    attr->__scope = contentionscope;
    return 0;
}
