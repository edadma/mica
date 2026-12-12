/* semget: the identifier of the semaphore set of a key, made if asked (POSIX.1-2024). XSI semaphores
   are between processes and there is one: no set exists and none can be made, and it answers -1 with
   errno ENOSYS (README.md § Porting: a port with them replaces the three functions together). */
#include <sys/sem.h>
#include <errno.h>

int semget(key_t key, int nsems, int semflg)
{
    (void)key;
    (void)nsems;
    (void)semflg;
    errno = ENOSYS;
    return -1;
}
