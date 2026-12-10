// lseek moves the offset from the start, from where it is and from the end, and answers where it
// lands; a position before the start, or any other whence (with a 32-bit int, one whose low 16 bits
// are SEEK_SET's), is EINVAL and moves nothing; a position past the end is allowed, and a write there
// leaves zeroes between the end and it (POSIX.1-2024 lseek).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
static void e(long r) { pd((int)r); pd(errno == EINVAL); errno = 0; }
int main(void) {
    char b[12];
    long wide = 65536L;
    int fd = open("f", O_RDWR), big = sizeof(int) > 2 ? (int)wide : 3;
    pd(lseek(fd, 2, SEEK_SET)); pd(read(fd, b, 2)); bytes(b, 2); eol();
    pd(lseek(fd, -1, SEEK_CUR)); pd(lseek(fd, 0, SEEK_END)); pd(lseek(fd, -6, SEEK_END)); eol();
    errno = 0;
    pd(lseek(fd, 4, SEEK_SET));
    e(lseek(fd, -1, SEEK_SET)); e(lseek(fd, -5, SEEK_CUR)); e(lseek(fd, -7, SEEK_END)); e(lseek(fd, 0, 3));
    e(lseek(fd, 0, -1)); e(lseek(fd, 1, big));
    pd(lseek(fd, 0, SEEK_CUR)); eol();
    pd(close(fd));
    fd = open("g", O_RDWR | O_CREAT | O_EXCL, 0600);
    pd(write(fd, "ab", 2)); pd(lseek(fd, 5, SEEK_SET)); pd(write(fd, "Z", 1)); pd(lseek(fd, 0, SEEK_END));
    pd(lseek(fd, 0, SEEK_SET)); pd(read(fd, b, 12)); bytes(b, 6); eol();
    pd(close(fd)); pd(unlink("g")); eol();
    return 0;
}
