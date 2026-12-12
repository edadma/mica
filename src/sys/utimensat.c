/* utimensat: would set the access and modification times of the file at path (POSIX.1-2024 futimens,
   docs/libc.md § Paths). No stub sets a time: answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int utimensat(int fd, const char *path, const struct timespec times[2], int flag)
{
    errno = ENOSYS;
    return -1;
}
