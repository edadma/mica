/* pthread_attr_setschedpolicy: sets *attr's scheduling policy to policy, SCHED_OTHER, SCHED_FIFO or
   SCHED_RR, and answers 0 (POSIX.1-2024); EINVAL, nothing set, for any other. The priority is left as
   it was. */
#include <errno.h>
#include <pthread.h>

int pthread_attr_setschedpolicy(pthread_attr_t *attr, int policy)
{
    if (policy != SCHED_OTHER && policy != SCHED_FIFO && policy != SCHED_RR)
        return EINVAL;
    attr->__policy = policy;
    return 0;
}
