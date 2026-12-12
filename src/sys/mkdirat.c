/* mkdirat: mkdir by a directory descriptor (POSIX.1-2024 mkdir, docs/libc.md § Paths). No stub makes
   a directory: answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int mkdirat(int fd, const char *path, mode_t mode)
{
    errno = ENOSYS;
    return -1;
}
