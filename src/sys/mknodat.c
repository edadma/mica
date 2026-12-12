/* mknodat: mknod by a directory descriptor (POSIX.1-2024 mknod, docs/libc.md § Paths). No stub makes
   a special file: answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int mknodat(int fd, const char *path, mode_t mode, dev_t dev)
{
    errno = ENOSYS;
    return -1;
}
