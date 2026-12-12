/* pthread_attr_setdetachstate: sets *attr's detach state to detachstate, PTHREAD_CREATE_JOINABLE or
   PTHREAD_CREATE_DETACHED, and answers 0 (POSIX.1-2024); EINVAL, nothing set, for any other. */
#include <errno.h>
#include <pthread.h>

int pthread_attr_setdetachstate(pthread_attr_t *attr, int detachstate)
{
    if (detachstate != PTHREAD_CREATE_JOINABLE && detachstate != PTHREAD_CREATE_DETACHED)
        return EINVAL;
    attr->__detach = detachstate;
    return 0;
}
