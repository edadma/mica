/* pthread_cond_timedwait: unlocks *mutex, waits until *cond is signalled or its clock, the one its
   attributes named, reads *abstime, and locks *mutex again (POSIX.1-2024): pthread_cond_clockwait
   on *cond's clock, answering as it does. */
#include <pthread.h>

int pthread_cond_timedwait(pthread_cond_t *restrict cond, pthread_mutex_t *restrict mutex,
    const struct timespec *restrict abstime)
{
    return pthread_cond_clockwait(cond, mutex, cond->__clock, abstime);
}
