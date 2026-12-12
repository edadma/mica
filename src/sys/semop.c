/* semop: operations on a semaphore set (POSIX.1-2024). semget gives no identifier, so semid is not a
   set's: it answers -1 with errno EINVAL. */
#include <sys/sem.h>
#include <errno.h>

int semop(int semid, struct sembuf *sops, size_t nsops)
{
    (void)semid;
    (void)sops;
    (void)nsops;
    errno = EINVAL;
    return -1;
}
