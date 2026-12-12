/* fchmodat: chmod by a directory descriptor (POSIX.1-2024 chmod, docs/libc.md § Paths). No stub
   changes a mode: answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int fchmodat(int fd, const char *path, mode_t mode, int flag)
{
    errno = ENOSYS;
    return -1;
}
