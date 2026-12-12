/* sem_wait: locks *sem, taking 1 from its value, and answers 0 (POSIX.1-2024). A value of 0 would be
   waited on until another thread posted the semaphore, and there is none: it answers -1 with errno
   EDEADLK, which POSIX allows of a deadlock detected, rather than wait for ever. The semaphore is
   as it was. */
#include <semaphore.h>
#include <errno.h>

int sem_wait(sem_t *sem)
{
    if (sem->__value == 0) {
        errno = EDEADLK;
        return -1;
    }
    sem->__value--;
    return 0;
}
