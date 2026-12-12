/* mkfifoat: mkfifo by a directory descriptor (POSIX.1-2024 mkfifo, docs/libc.md § Paths). No stub
   makes a FIFO: answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int mkfifoat(int fd, const char *path, mode_t mode)
{
    errno = ENOSYS;
    return -1;
}
