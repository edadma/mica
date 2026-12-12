/* linkat: link by directory descriptors (POSIX.1-2024 link, docs/libc.md § Paths). No stub makes a
   link: answers -1 with errno ENOSYS. */
#include <unistd.h>
#include <errno.h>

int linkat(int fd1, const char *path1, int fd2, const char *path2, int flag)
{
    errno = ENOSYS;
    return -1;
}
