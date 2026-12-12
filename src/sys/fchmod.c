/* fchmod: would set the mode of the file open at fildes (POSIX.1-2024 fchmod, docs/libc.md § Paths).
   No stub changes a mode: answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int fchmod(int fildes, mode_t mode)
{
    errno = ENOSYS;
    return -1;
}
