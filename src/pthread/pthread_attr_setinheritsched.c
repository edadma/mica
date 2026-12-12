/* pthread_attr_setinheritsched: sets *attr's scheduling inheritance to inheritsched,
   PTHREAD_INHERIT_SCHED or PTHREAD_EXPLICIT_SCHED, and answers 0 (POSIX.1-2024); EINVAL, nothing set,
   for any other. */
#include <errno.h>
#include <pthread.h>

int pthread_attr_setinheritsched(pthread_attr_t *attr, int inheritsched)
{
    if (inheritsched != PTHREAD_INHERIT_SCHED && inheritsched != PTHREAD_EXPLICIT_SCHED)
        return EINVAL;
    attr->__inherit = inheritsched;
    return 0;
}
