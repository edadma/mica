/* pthread_rwlock_timedwrlock: takes the write lock on *rwlock, or gives up once CLOCK_REALTIME reads
   *abstime (POSIX.1-2024): pthread_rwlock_clockwrlock on that clock, answering as it does. */
#include <pthread.h>

int pthread_rwlock_timedwrlock(pthread_rwlock_t *restrict rwlock, const struct timespec *restrict abstime)
{
    return pthread_rwlock_clockwrlock(rwlock, CLOCK_REALTIME, abstime);
}
