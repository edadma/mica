/* writev: write from the iovcnt buffers of iov, in order (POSIX.1-2024 writev, docs/libc.md
   § Descriptors): one write for each buffer, stopping at the first that comes short. Answers the
   bytes written; or -1 with errno EINVAL where iovcnt is not above zero or is past IOV_MAX or the
   lengths add up past SSIZE_MAX, nothing written; or -1 with write's errno where the first write
   fails. A write that fails after bytes were written ends the call with their count. */
#include <errno.h>
#include <limits.h>
#include <sys/uio.h>
#include <unistd.h>

ssize_t writev(int fd, const struct iovec *iov, int iovcnt)
{
    size_t left = SSIZE_MAX;
    ssize_t total = 0;
    int i;

    if (iovcnt <= 0 || iovcnt > IOV_MAX) {
        errno = EINVAL;
        return -1;
    }
    for (i = 0; i < iovcnt; i++) {
        if (iov[i].iov_len > left) {
            errno = EINVAL;
            return -1;
        }
        left -= iov[i].iov_len;
    }
    for (i = 0; i < iovcnt; i++) {
        ssize_t r = write(fd, iov[i].iov_base, iov[i].iov_len);

        if (r < 0)
            return total ? total : -1;
        total += r;
        if ((size_t)r < iov[i].iov_len)
            break;
    }
    return total;
}
