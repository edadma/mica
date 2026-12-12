/* pthread_barrier_init: makes *barrier a barrier that count threads must reach before any goes on,
   and answers 0 (POSIX.1-2024); EINVAL, nothing made, for a count of 0. *attr's one attribute,
   whether the barrier is shared between processes, changes nothing with one process and is not
   read. */
#include <errno.h>
#include <pthread.h>

int pthread_barrier_init(pthread_barrier_t *restrict barrier, const pthread_barrierattr_t *restrict attr,
    unsigned count)
{
    (void)attr;
    if (count == 0)
        return EINVAL;
    barrier->__count = count;
    barrier->__waiting = 0;
    return 0;
}
