/* fchdir: would make the directory open at fildes the working directory (POSIX.1-2024 fchdir,
   docs/libc.md § Paths). No stub keeps a working directory: answers -1 with errno ENOSYS. */
#include <unistd.h>
#include <errno.h>

int fchdir(int fildes)
{
    errno = ENOSYS;
    return -1;
}
