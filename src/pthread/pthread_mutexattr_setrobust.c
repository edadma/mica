/* pthread_mutexattr_setrobust: sets *attr's robustness to robust, PTHREAD_MUTEX_STALLED or
   PTHREAD_MUTEX_ROBUST, and answers 0 (POSIX.1-2024); EINVAL, nothing set, for any other. */
#include <errno.h>
#include <pthread.h>

int pthread_mutexattr_setrobust(pthread_mutexattr_t *attr, int robust)
{
    if (robust != PTHREAD_MUTEX_STALLED && robust != PTHREAD_MUTEX_ROBUST)
        return EINVAL;
    attr->__robust = robust;
    return 0;
}
