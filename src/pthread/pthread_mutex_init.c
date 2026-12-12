/* pthread_mutex_init: makes *mutex an unlocked mutex with the attributes of *attr, or the default
   ones where attr is null, and answers 0 (POSIX.1-2024). The default mutex is what
   pthread_mutexattr_init's attributes make: type PTHREAD_MUTEX_DEFAULT, stalled, of no protocol, its
   priority ceiling the lowest. */
#include "__pthread.h"

int pthread_mutex_init(pthread_mutex_t *restrict mutex, const pthread_mutexattr_t *restrict attr)
{
    mutex->__type = attr ? attr->__type : PTHREAD_MUTEX_DEFAULT;
    mutex->__robust = attr ? attr->__robust : PTHREAD_MUTEX_STALLED;
    mutex->__protocol = attr ? attr->__protocol : PTHREAD_PRIO_NONE;
    mutex->__ceiling = attr ? attr->__ceiling : __YALIBC_PRIO_MIN;
    mutex->__count = 0;
    mutex->__owner = 0;
    return 0;
}
