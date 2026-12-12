// dprintf and vdprintf format as fprintf does and write the bytes to a descriptor, answering their
// number — more of them than one of its writes carries, too, and none for an empty result. An fd that
// is not open, is not open for writing or is negative is a negative answer with EBADF, and a negative
// fd never reaches a memory stream (POSIX.1-2024 dprintf, vdprintf).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdlib.h>
#include <unistd.h>
static void e(long r, int want) { pd((int)r); pd(errno == want); errno = 0; }
static int v(int fd, const char *format, ...) {
    va_list ap; int r;
    va_start(ap, format); r = vdprintf(fd, format, ap); va_end(ap);
    return r;
}
int main(void) {
    char *mp;
    size_t ms;
    FILE *m;
    int fd = open("g", O_WRONLY | O_CREAT | O_TRUNC, 0600);
    errno = 0;
    pd(dprintf(fd, "%d-%s|", 42, "abc")); pd(dprintf(fd, "%s", "")); pd(dprintf(fd, "%040d|%040d\n", 1, 2));
    pd(v(fd, "%c%c", 'x', 'y')); pd((int)lseek(fd, 0, SEEK_CUR)); pd(errno == 0); eol();
    close(fd);
    e(dprintf(6, "x"), EBADF); e(dprintf(-1, "x"), EBADF); e(dprintf(0, "x"), EBADF); e(v(6, "%d", 1), EBADF); eol();
    m = open_memstream(&mp, &ms); fputs("in", m); e(dprintf(-1, "zz"), EBADF); fclose(m); pu((unsigned)ms); bytes(mp, 2);
    free(mp); eol();
    fflush(stdout);
    pd(dprintf(1, "to %s %d\n", "stdout", 5)); eol();
    return 0;
}
