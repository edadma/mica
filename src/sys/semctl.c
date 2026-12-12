/* semctl: a semaphore set's status or values read or set, or the set removed (POSIX.1-2024). semget
   gives no identifier, so semid is not a set's: it answers -1 with errno EINVAL, and the fourth
   argument a command takes is not read. */
#include <sys/sem.h>
#include <errno.h>

int semctl(int semid, int semnum, int cmd, ...)
{
    (void)semid;
    (void)semnum;
    (void)cmd;
    errno = EINVAL;
    return -1;
}
