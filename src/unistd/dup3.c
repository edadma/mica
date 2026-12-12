/* dup3: dup2 with the new descriptor's flags, O_CLOEXEC and O_CLOFORK (POSIX.1-2024 dup3,
   docs/libc.md § Descriptors). The system cannot duplicate a descriptor, so it fails: -1 with errno
   EINVAL where the two descriptors are equal or flag holds another bit, EBADF for an fd that is not
   open or a negative fd2, else ENOSYS. */
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include "__fd.h"

int dup3(int fd, int fd2, int flag)
{
    if (fd == fd2 || flag & ~(O_CLOEXEC | O_CLOFORK))
        errno = EINVAL;
    else if (__yalibc_fd_open(fd) == 0)
        errno = fd2 < 0 ? EBADF : ENOSYS;
    return -1;
}
