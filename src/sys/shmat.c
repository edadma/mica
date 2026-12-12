/* shmat: attaches a shared memory segment (POSIX.1-2024). shmget gives no identifier, so shmid is not
   a segment's: it answers SHM_FAILED with errno EINVAL. */
#include <sys/shm.h>
#include <errno.h>

void *shmat(int shmid, const void *shmaddr, int shmflg)
{
    (void)shmid;
    (void)shmaddr;
    (void)shmflg;
    errno = EINVAL;
    return SHM_FAILED;
}
