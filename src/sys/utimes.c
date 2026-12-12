/* utimes: would set the access and modification times of the file at path, in microseconds
   (POSIX.1-2024 utimes, docs/libc.md § Paths). No stub sets a time: answers -1 with errno ENOSYS. */
#include <sys/time.h>
#include <errno.h>

int utimes(const char *path, const struct timeval times[2])
{
    errno = ENOSYS;
    return -1;
}
