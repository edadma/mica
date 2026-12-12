/* pthread_cond_clockwait: unlocks *mutex, waits until *cond is signalled or the clock clock_id reads
   *abstime, and locks *mutex again (POSIX.1-2024). A mutex the thread does not hold answers EPERM.
   Only another thread could signal *cond and there is none, so the wait always ends at the time: it
   answers ETIMEDOUT (at once for a time passed), or EINVAL, after no wait, for a clock that is
   neither CLOCK_REALTIME nor CLOCK_MONOTONIC or a tv_nsec outside [0, 1e9). *mutex is unlocked for
   the wait however many times the thread holds it, and then held as many times again. */
#include <errno.h>
#include "__pthread.h"

int pthread_cond_clockwait(pthread_cond_t *restrict cond, pthread_mutex_t *restrict mutex, clockid_t clock_id,
    const struct timespec *restrict abstime)
{
    unsigned int held = mutex->__count;
    int r;

    (void)cond;
    if (mutex->__owner != __YALIBC_THREAD)
        return EPERM;
    mutex->__count = 0;
    mutex->__owner = 0;
    r = __yalibc_pthread_wait(clock_id, abstime);
    mutex->__count = held;
    mutex->__owner = __YALIBC_THREAD;
    return r;
}
