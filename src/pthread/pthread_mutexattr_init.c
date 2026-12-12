/* pthread_mutexattr_init: makes *attr a mutex attributes object of the default values and answers 0
   (POSIX.1-2024): type PTHREAD_MUTEX_DEFAULT, stalled, of no protocol, the lowest priority ceiling
   (1, SCHED_FIFO's lowest priority), private to the process. */
#include "__pthread.h"

int pthread_mutexattr_init(pthread_mutexattr_t *attr)
{
    attr->__type = PTHREAD_MUTEX_DEFAULT;
    attr->__robust = PTHREAD_MUTEX_STALLED;
    attr->__protocol = PTHREAD_PRIO_NONE;
    attr->__ceiling = __YALIBC_PRIO_MIN;
    attr->__pshared = PTHREAD_PROCESS_PRIVATE;
    return 0;
}
