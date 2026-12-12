/* shm_unlink: removes the name of a shared memory object (POSIX.1-2024). No name is one's: it
   answers -1 with errno ENOENT. */
#include <sys/mman.h>
#include <errno.h>

int shm_unlink(const char *name)
{
    (void)name;
    errno = ENOENT;
    return -1;
}
