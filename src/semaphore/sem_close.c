/* sem_close: closes a named semaphore sem_open opened (POSIX.1-2024). sem_open opens none, so *sem
   is not one: it answers -1 with errno EINVAL, *sem not touched. */
#include <semaphore.h>
#include <errno.h>

int sem_close(sem_t *sem)
{
    (void)sem;
    errno = EINVAL;
    return -1;
}
