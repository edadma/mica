// read, write, lseek and close of an fd that is not open — one closed, one never opened, a negative
// one, and with a 32-bit int one whose low 16 bits name stdout — answer -1 with errno EBADF, and
// isatty 0 with EBADF; so do read of an fd open only for writing and write of one open only for
// reading, and a count of 0 is checked as any other (POSIX.1-2024 read, write, lseek, close, isatty).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <unistd.h>
static void e(long r) { pd((int)r); pd(errno == EBADF); errno = 0; }
int main(void) {
    char b[2];
    long wide = 65537L;
    int fds[4], i;
    errno = 0;
    e(write(0, "x", 1)); e(read(1, b, 1)); e(read(1, b, 0)); eol();
    pd(close(0)); eol();
    fds[0] = 0; fds[1] = 6; fds[2] = -1; fds[3] = sizeof(int) > 2 ? (int)wide : -2;
    for (i = 0; i < 4; i++) {
        e(read(fds[i], b, 1)); e(write(fds[i], "x", 1)); e(lseek(fds[i], 0, SEEK_SET)); e(close(fds[i]));
        pd(isatty(fds[i])); pd(errno == EBADF); errno = 0; eol();
    }
    e(read(6, b, 0)); e(write(6, "", 0)); eol();
    return 0;
}
