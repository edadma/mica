/* fchown: would set the owner and group of the file open at fildes (POSIX.1-2024 fchown,
   docs/libc.md § Paths). No stub sets them: answers -1 with errno ENOSYS. */
#include <unistd.h>
#include <errno.h>

int fchown(int fildes, uid_t owner, gid_t group)
{
    errno = ENOSYS;
    return -1;
}
