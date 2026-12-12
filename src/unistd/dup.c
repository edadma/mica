/* dup: a second descriptor for the file open at fd (POSIX.1-2024 dup, docs/libc.md § Descriptors).
   The system cannot duplicate a descriptor, so it fails: -1 with errno EBADF for an fd that is not
   open, else ENOSYS. */
#include <errno.h>
#include <unistd.h>
#include "__fd.h"

int dup(int fd)
{
    if (__yalibc_fd_open(fd) == 0)
        errno = ENOSYS;
    return -1;
}
