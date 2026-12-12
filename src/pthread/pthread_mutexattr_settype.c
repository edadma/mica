/* pthread_mutexattr_settype: sets *attr's mutex type to type, PTHREAD_MUTEX_DEFAULT,
   PTHREAD_MUTEX_NORMAL, PTHREAD_MUTEX_ERRORCHECK or PTHREAD_MUTEX_RECURSIVE, and answers 0
   (POSIX.1-2024); EINVAL, nothing set, for any other. */
#include <errno.h>
#include <pthread.h>

int pthread_mutexattr_settype(pthread_mutexattr_t *attr, int type)
{
    if (type < PTHREAD_MUTEX_DEFAULT || type > PTHREAD_MUTEX_RECURSIVE)
        return EINVAL;
    attr->__type = type;
    return 0;
}
