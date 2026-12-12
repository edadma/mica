/* pthread_mutexattr_setprioceiling: sets *attr's priority ceiling to prioceiling, one of
   SCHED_FIFO's priorities, 1 to 32, and answers 0 (POSIX.1-2024); EINVAL, nothing set, for any
   other. */
#include <errno.h>
#include "__pthread.h"

int pthread_mutexattr_setprioceiling(pthread_mutexattr_t *attr, int prioceiling)
{
    if (prioceiling < __YALIBC_PRIO_MIN || prioceiling > __YALIBC_PRIO_MAX)
        return EINVAL;
    attr->__ceiling = prioceiling;
    return 0;
}
