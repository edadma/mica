/* sem_trywait: locks *sem if its value is over 0, taking 1 from it, and answers 0 (POSIX.1-2024);
   -1 with errno EAGAIN, the semaphore as it was, for a value of 0. */
#include <semaphore.h>
#include <errno.h>

int sem_trywait(sem_t *sem)
{
    if (sem->__value == 0) {
        errno = EAGAIN;
        return -1;
    }
    sem->__value--;
    return 0;
}
