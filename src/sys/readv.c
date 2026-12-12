/* readv: read into the iovcnt buffers of iov, each filled before the next is begun (POSIX.1-2024
   readv, docs/libc.md § Descriptors): one read for each buffer, stopping at the first that comes
   short. Answers the bytes read; or -1 with errno EINVAL where iovcnt is not above zero or is past
   IOV_MAX or the lengths add up past SSIZE_MAX, nothing read; or -1 with read's errno where the first
   read fails. A read that fails after bytes were read ends the call with their count. */
#include <errno.h>
#include <limits.h>
#include <sys/uio.h>
#include <unistd.h>

ssize_t readv(int fd, const struct iovec *iov, int iovcnt)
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
        ssize_t r = read(fd, iov[i].iov_base, iov[i].iov_len);

        if (r < 0)
            return total ? total : -1;
        total += r;
        if ((size_t)r < iov[i].iov_len)
            break;
    }
    return total;
}
