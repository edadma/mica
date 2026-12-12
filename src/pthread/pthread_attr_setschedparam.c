/* pthread_attr_setschedparam: sets *attr's scheduling parameters to *param and answers 0
   (POSIX.1-2024). The priority must be one of *attr's policy as it then is: 0 for SCHED_OTHER, 1 to
   32 for SCHED_FIFO and SCHED_RR; any other answers EINVAL, nothing set. */
#include <errno.h>
#include "__pthread.h"

int pthread_attr_setschedparam(pthread_attr_t *restrict attr, const struct sched_param *restrict param)
{
    int p = param->sched_priority;

    if (attr->__policy == SCHED_OTHER ? p != 0 : p < __YALIBC_PRIO_MIN || p > __YALIBC_PRIO_MAX)
        return EINVAL;
    attr->__priority = p;
    return 0;
}
