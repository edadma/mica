/* symlinkat: symlink by a directory descriptor (POSIX.1-2024 symlink, docs/libc.md § Paths). No stub
   makes a symbolic link: answers -1 with errno ENOSYS. */
#include <unistd.h>
#include <errno.h>

int symlinkat(const char *path1, int fd, const char *path2)
{
    errno = ENOSYS;
    return -1;
}
