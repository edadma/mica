/* sem_init: makes *sem an unnamed semaphore of value value and answers 0 (POSIX.1-2024); -1 with
   errno EINVAL, nothing made, for a value over SEM_VALUE_MAX. pshared, whether the semaphore is
   shared between processes, changes nothing with one process and is not read. */
#include <semaphore.h>
#include <errno.h>
#include <limits.h>

int sem_init(sem_t *sem, int pshared, unsigned value)
{
    (void)pshared;
    if (value > SEM_VALUE_MAX) {
        errno = EINVAL;
        return -1;
    }
    sem->__value = value;
    return 0;
}
