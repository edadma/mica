/* sem_post: unlocks *sem, adding 1 to its value, and answers 0 (POSIX.1-2024); no thread can be
   waiting for it. A value of SEM_VALUE_MAX answers -1 with errno EOVERFLOW, the semaphore as it
   was. */
#include <semaphore.h>
#include <errno.h>
#include <limits.h>

int sem_post(sem_t *sem)
{
    if (sem->__value >= SEM_VALUE_MAX) {
        errno = EOVERFLOW;
        return -1;
    }
    sem->__value++;
    return 0;
}
