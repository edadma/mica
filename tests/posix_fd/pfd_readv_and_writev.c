// readv fills each buffer of its list before the next and stops at the end of the file; writev writes
// them in order; a buffer of no bytes is passed over. A count that is not above zero or is past
// IOV_MAX, or lengths adding up past SSIZE_MAX, is EINVAL with nothing read or written, and an fd not
// open (or not open that way) is EBADF (POSIX.1-2024 readv, writev).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <sys/uio.h>
#include <unistd.h>
static void e(long r, int want) { pd((int)r); pd(errno == want); errno = 0; }
static void ok(long r) { pd((int)r); pd(errno == 0); errno = 0; }
static struct iovec many[IOV_MAX + 1];
int main(void) {
    char a[3], b[2], c[4];
    struct iovec v[3], w[3];
    int fd = open("f", O_RDONLY);
    v[0].iov_base = a; v[0].iov_len = 3; v[1].iov_base = b; v[1].iov_len = 2; v[2].iov_base = c; v[2].iov_len = 4;
    errno = 0;
    ok(readv(fd, v, 3)); bytes(a, 3); bytes(b, 2); bytes(c, 3); eol();
    ok(readv(fd, v, 3)); eol();
    lseek(fd, 0, SEEK_SET); v[1].iov_len = 0;
    ok(readv(fd, v, 2)); ok(readv(fd, v, 1)); bytes(a, 3); eol();
    e(readv(fd, v, 0), EINVAL); e(readv(fd, v, -1), EINVAL); e(readv(fd, many, IOV_MAX + 1), EINVAL);
    v[0].iov_len = SSIZE_MAX; v[1].iov_len = 1;
    e(readv(fd, v, 2), EINVAL); pd((int)lseek(fd, 0, SEEK_CUR)); e(readv(6, v + 2, 1), EBADF); e(readv(1, v + 2, 1), EBADF);
    eol();
    close(fd);
    fd = open("g", O_WRONLY | O_CREAT | O_TRUNC, 0600);
    w[0].iov_base = (void *)"ab"; w[0].iov_len = 2; w[1].iov_base = (void *)""; w[1].iov_len = 0;
    w[2].iov_base = (void *)"cde"; w[2].iov_len = 3;
    ok(writev(fd, w, 3)); ok(writev(fd, w + 2, 1)); e(writev(fd, w, 0), EINVAL); e(writev(fd, many, IOV_MAX + 1), EINVAL);
    w[0].iov_len = SSIZE_MAX; w[1].iov_len = 1;
    e(writev(fd, w, 2), EINVAL); e(writev(6, w + 2, 1), EBADF); e(writev(0, w + 2, 1), EBADF); eol();
    close(fd);
    return 0;
}
