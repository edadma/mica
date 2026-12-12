/* posix_close: close, with a flag saying what an interrupted close leaves (POSIX.1-2024 posix_close,
   docs/libc.md § Descriptors). No close here is interrupted, so POSIX_CLOSE_RESTART changes nothing.
   Answers what close does, or -1 with errno EINVAL, fd still open, where flag holds another bit. */
#include <errno.h>
#include <unistd.h>

int posix_close(int fd, int flag)
{
    if (flag & ~POSIX_CLOSE_RESTART) {
        errno = EINVAL;
        return -1;
    }
    return close(fd);
}
