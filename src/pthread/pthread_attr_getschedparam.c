/* pthread_attr_getschedparam: stores *attr's scheduling parameters, its priority, in *param and
   answers 0 (POSIX.1-2024). */
#include <pthread.h>

int pthread_attr_getschedparam(const pthread_attr_t *restrict attr, struct sched_param *restrict param)
{
    param->sched_priority = attr->__priority;
    return 0;
}
