/* shmctl: a shared memory segment's status read, set or the segment removed (POSIX.1-2024). shmget
   gives no identifier, so shmid is not a segment's: it answers -1 with errno EINVAL. */
#include <sys/shm.h>
#include <errno.h>

int shmctl(int shmid, int cmd, struct shmid_ds *buf)
{
    (void)shmid;
    (void)cmd;
    (void)buf;
    errno = EINVAL;
    return -1;
}
