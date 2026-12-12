/* pthread_mutexattr_setprotocol: sets *attr's protocol to protocol, PTHREAD_PRIO_NONE,
   PTHREAD_PRIO_INHERIT or PTHREAD_PRIO_PROTECT, and answers 0 (POSIX.1-2024); EINVAL, nothing set,
   for any other. With one thread, whose priority no other can raise, the three lock alike. */
#include <errno.h>
#include <pthread.h>

int pthread_mutexattr_setprotocol(pthread_mutexattr_t *attr, int protocol)
{
    if (protocol < PTHREAD_PRIO_NONE || protocol > PTHREAD_PRIO_PROTECT)
        return EINVAL;
    attr->__protocol = protocol;
    return 0;
}
