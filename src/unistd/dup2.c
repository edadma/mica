/* dup2: fd2 made a descriptor for the file open at fd (POSIX.1-2024 dup2, docs/libc.md
   § Descriptors). Where the two are equal it answers fd2 and does nothing, as the page says; the
   system cannot duplicate a descriptor, so any other pair fails. -1 with errno EBADF for an fd that
   is not open or a negative fd2, else ENOSYS. */
#include <errno.h>
#include <unistd.h>
#include "__fd.h"

int dup2(int fd, int fd2)
{
    if (__yalibc_fd_open(fd))
        return -1;
    if (fd2 == fd)
        return fd2;
    errno = fd2 < 0 ? EBADF : ENOSYS;
    return -1;
}
