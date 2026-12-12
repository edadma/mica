/* pthread_mutex_timedlock: locks *mutex, or gives up once CLOCK_REALTIME reads *abstime
   (POSIX.1-2024): pthread_mutex_clocklock on that clock. */
#include <pthread.h>

int pthread_mutex_timedlock(pthread_mutex_t *restrict mutex, const struct timespec *restrict abstime)
{
    return pthread_mutex_clocklock(mutex, CLOCK_REALTIME, abstime);
}
