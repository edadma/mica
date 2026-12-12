/* chdir: would make path the working directory (POSIX.1-2024 chdir, docs/libc.md § Paths). No stub
   keeps a working directory: answers -1 with errno ENOSYS. A port that has one supplies chdir, fchdir
   and getcwd together. */
#include <unistd.h>
#include <errno.h>

int chdir(const char *path)
{
    errno = ENOSYS;
    return -1;
}
