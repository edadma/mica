/* ftruncate: the file open at fd made length bytes long (POSIX.1-2024 ftruncate, docs/libc.md
   § Descriptors). The system cannot shorten a file through its descriptor, so it fails: -1 with errno
   EINVAL for a negative length, EBADF for an fd that is not open, else ENOSYS. */
#include <errno.h>
#include <unistd.h>
#include "__fd.h"

int ftruncate(int fd, off_t length)
{
    if (length < 0)
        errno = EINVAL;
    else if (__yalibc_fd_open(fd) == 0)
        errno = ENOSYS;
    return -1;
}
