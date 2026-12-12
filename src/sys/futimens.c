/* futimens: would set the access and modification times of the file open at fildes (POSIX.1-2024
   futimens, docs/libc.md § Paths). No stub sets a time: answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int futimens(int fildes, const struct timespec times[2])
{
    errno = ENOSYS;
    return -1;
}
