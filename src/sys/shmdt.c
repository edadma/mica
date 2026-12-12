/* shmdt: detaches the shared memory segment attached at shmaddr (POSIX.1-2024). None is attached
   anywhere, so shmaddr is not a segment's first address: it answers -1 with errno EINVAL. */
#include <sys/shm.h>
#include <errno.h>

int shmdt(const void *shmaddr)
{
    (void)shmaddr;
    errno = EINVAL;
    return -1;
}
