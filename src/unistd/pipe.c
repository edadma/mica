/* pipe: a pipe made, its two ends' descriptors stored at fd (POSIX.1-2024 pipe, docs/libc.md
   § Descriptors). The system has no pipes to make: -1 with errno ENOSYS, fd untouched. */
#include <errno.h>
#include <unistd.h>

int pipe(int fd[2])
{
    (void)fd;
    errno = ENOSYS;
    return -1;
}
