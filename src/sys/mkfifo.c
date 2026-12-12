/* mkfifo: would make a FIFO at path (POSIX.1-2024 mkfifo, docs/libc.md § Paths). No stub makes one:
   answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int mkfifo(const char *path, mode_t mode)
{
    errno = ENOSYS;
    return -1;
}
