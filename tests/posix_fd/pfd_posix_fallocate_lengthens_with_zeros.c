// posix_fallocate leaves a file that already reaches offset + len as it is, lengthens a shorter one to
// it with zero bytes — more of them than one of its writes carries, too — and puts the file offset
// back. It answers the error number and leaves errno alone: EINVAL for a negative offset or a len not
// above zero, EFBIG where their sum is past an off_t, EBADF for an fd that is not open or is open
// only for reading, ESPIPE for the console (POSIX.1-2024 posix_fallocate).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <unistd.h>
static void n(int r, int want) { pd(r == want); pd(errno == 0); errno = 0; }
int main(void) {
    char b[8];
    int fd = open("f", O_RDWR), i, z = 0;
    errno = 0;
    lseek(fd, 1, SEEK_SET);
    n(posix_fallocate(fd, 0, 3), 0); pd((int)lseek(fd, 0, SEEK_END)); lseek(fd, 1, SEEK_SET);
    n(posix_fallocate(fd, 2, 4), 0); pd((int)lseek(fd, 0, SEEK_CUR)); pd((int)lseek(fd, 0, SEEK_END)); eol();
    lseek(fd, 0, SEEK_SET); pd((int)read(fd, b, 8)); bytes(b, 6); eol();
    n(posix_fallocate(fd, 20, 20), 0); pd((int)lseek(fd, 0, SEEK_CUR)); pd((int)lseek(fd, 6, SEEK_SET));
    for (i = 0; i < 34 && read(fd, b, 1) == 1 && b[0] == 0; i++) z++;
    pd(z); pd((int)read(fd, b, 1)); eol();
    n(posix_fallocate(fd, -1, 1), EINVAL); n(posix_fallocate(fd, 0, 0), EINVAL); n(posix_fallocate(fd, 0, -1), EINVAL);
    n(posix_fallocate(fd, LONG_MAX, 1), EFBIG); n(posix_fallocate(fd, 1, LONG_MAX), EFBIG); n(posix_fallocate(6, 0, 1), EBADF);
    n(posix_fallocate(1, 0, 1), ESPIPE); pd((int)lseek(fd, 0, SEEK_END)); eol();
    close(fd);
    fd = open("f", O_RDONLY); n(posix_fallocate(fd, 0, 1), EBADF); n(posix_fallocate(fd, 0, 99), EBADF);
    pd((int)lseek(fd, 0, SEEK_END)); eol();
    close(fd);
    fd = open("f", O_WRONLY | O_TRUNC); pd((int)write(fd, "ok", 2)); eol();
    close(fd);
    return 0;
}
