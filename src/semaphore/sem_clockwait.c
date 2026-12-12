/* sem_clockwait: locks *sem, or gives up once the clock clock_id reads *abstime (POSIX.1-2024). A
   value over 0 has 1 taken from it and the answer is 0, the clock and *abstime not looked at. A
   value of 0 can never be posted, there being no other thread, and is waited on: until the time,
   answering -1 with errno ETIMEDOUT (at once for a time passed), or not at all, with errno EINVAL,
   for a clock that is neither CLOCK_REALTIME nor CLOCK_MONOTONIC or a tv_nsec outside [0, 1e9). */
#include <semaphore.h>
#include <errno.h>
#include "__pthread.h"

int sem_clockwait(sem_t *restrict sem, clockid_t clock_id, const struct timespec *restrict abstime)
{
    if (sem->__value == 0) {
        errno = __yalibc_pthread_wait(clock_id, abstime);
        return -1;
    }
    sem->__value--;
    return 0;
}
