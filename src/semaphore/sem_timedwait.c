/* sem_timedwait: locks *sem, or gives up once CLOCK_REALTIME reads *abstime (POSIX.1-2024):
   sem_clockwait on that clock, answering as it does. */
#include <semaphore.h>

int sem_timedwait(sem_t *restrict sem, const struct timespec *restrict abstime)
{
    return sem_clockwait(sem, CLOCK_REALTIME, abstime);
}
