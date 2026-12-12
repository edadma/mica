// pread and pwrite read and write at the offset given and leave the file offset where it was: a read
// across the end is short, one at or past it 0, a count of 0 is 0; a write past the middle lengthens
// the file. A negative offset is EINVAL, an fd that is not open EBADF, the console ESPIPE, and the
// file offset is unmoved by each (POSIX.1-2024 pread, pwrite).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
static void e(long r, int want) { pd((int)r); pd(errno == want); errno = 0; }
static void ok(long r) { pd((int)r); pd(errno == 0); errno = 0; }
int main(void) {
    char b[8];
    int fd = open("f", O_RDWR);
    errno = 0;
    pd((int)lseek(fd, 2, SEEK_SET)); ok(pread(fd, b, 3, 4)); bytes(b, 3); pd((int)lseek(fd, 0, SEEK_CUR)); eol();
    ok(pread(fd, b, 8, 6)); bytes(b, 2); ok(pread(fd, b, 8, 8)); ok(pread(fd, b, 8, 100)); ok(pread(fd, b, 0, 0));
    pd((int)lseek(fd, 0, SEEK_CUR)); eol();
    ok(pwrite(fd, "XY", 2, 0)); ok(pwrite(fd, "Z", 1, 8)); pd((int)lseek(fd, 0, SEEK_CUR)); ok(read(fd, b, 2));
    bytes(b, 2); eol();
    e(pread(fd, b, 1, -1), EINVAL); e(pwrite(fd, b, 1, -1), EINVAL); e(pread(6, b, 1, 0), EBADF);
    e(pwrite(6, b, 1, 0), EBADF); e(pread(0, b, 1, 0), ESPIPE); e(pwrite(1, b, 1, 0), ESPIPE);
    pd((int)lseek(fd, 0, SEEK_CUR)); eol();
    close(fd);
    return 0;
}
