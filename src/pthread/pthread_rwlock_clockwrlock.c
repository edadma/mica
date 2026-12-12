/* pthread_rwlock_clockwrlock: takes the write lock on *rwlock, or gives up once the clock clock_id
   reads *abstime (POSIX.1-2024). A lock nobody holds is taken, the clock and *abstime not looked
   at. A lock held for reading or writing can never be released, the holder being the only thread,
   which waits: until the time, answering ETIMEDOUT (at once for a time passed), or not at all,
   answering EINVAL, for a clock that is neither CLOCK_REALTIME nor CLOCK_MONOTONIC or a tv_nsec
   outside [0, 1e9). The lock is held as before. */
#include <errno.h>
#include "__pthread.h"

int pthread_rwlock_clockwrlock(pthread_rwlock_t *restrict rwlock, clockid_t clock_id,
    const struct timespec *restrict abstime)
{
    int r = pthread_rwlock_trywrlock(rwlock);

    return r == EBUSY ? __yalibc_pthread_wait(clock_id, abstime) : r;
}
