/* sem_open: opens a named semaphore, making it if asked (POSIX.1-2024). There is no name space for
   semaphores: none exists and none can be made, and it answers SEM_FAILED with errno ENOSYS; the
   mode and value O_CREAT takes are not read (README.md § Porting: a port with named semaphores
   replaces sem_open, sem_close and sem_unlink together). */
#include <semaphore.h>
#include <errno.h>

sem_t *sem_open(const char *name, int oflag, ...)
{
    (void)name;
    (void)oflag;
    errno = ENOSYS;
    return SEM_FAILED;
}
