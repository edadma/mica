/* pthread_mutex_clocklock: locks *mutex, or gives up once the clock clock_id reads *abstime
   (POSIX.1-2024). An unlocked mutex, or a recursive one the thread holds, is locked as
   pthread_mutex_trylock locks it, the clock and *abstime not looked at. A mutex of type
   PTHREAD_MUTEX_ERRORCHECK or PTHREAD_MUTEX_DEFAULT that the thread holds answers EDEADLK at once.
   One of type PTHREAD_MUTEX_NORMAL can never be unlocked, the holder being the only thread, which
   waits: until the time, answering ETIMEDOUT (at once for a time passed), or not at all, answering
   EINVAL, for a clock that is neither CLOCK_REALTIME nor CLOCK_MONOTONIC or a tv_nsec outside
   [0, 1e9). The mutex is held as before. */
#include <errno.h>
#include "__pthread.h"

int pthread_mutex_clocklock(pthread_mutex_t *restrict mutex, clockid_t clock_id,
    const struct timespec *restrict abstime)
{
    int r = pthread_mutex_trylock(mutex);

    if (r != EBUSY)
        return r;
    if (mutex->__type != PTHREAD_MUTEX_NORMAL)
        return EDEADLK;
    return __yalibc_pthread_wait(clock_id, abstime);
}
