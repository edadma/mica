/* pthread_rwlock_timedrdlock: takes a read lock on *rwlock, or gives up once CLOCK_REALTIME reads
   *abstime (POSIX.1-2024): pthread_rwlock_clockrdlock on that clock, answering as it does. */
#include <pthread.h>

int pthread_rwlock_timedrdlock(pthread_rwlock_t *restrict rwlock, const struct timespec *restrict abstime)
{
    return pthread_rwlock_clockrdlock(rwlock, CLOCK_REALTIME, abstime);
}
