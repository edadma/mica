// fdopen's mode is r, w or a, then b and + each at most once, in either order: each such mode makes
// a stream, closed again by fclose; any other — empty, another letter first, a letter repeated, a
// letter POSIX does not list — is NULL with errno EINVAL, the fd left open; the mode is checked
// before the fd (POSIX.1-2024 fdopen).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
static void attempt(const char *mode) {
    int fd = open("f", O_RDWR);
    FILE *f;
    errno = 0;
    f = fdopen(fd, mode);
    if (f) pd(fclose(f));
    else { pd(-2); pd(errno == EINVAL); pd(close(fd)); }
}
int main(void) {
    static const char *good[] = { "r", "rb", "r+", "rb+", "r+b", "w", "wb", "w+", "wb+", "w+b", "a", "ab", "a+", "ab+", "a+b" };
    static const char *bad[] = { "", "x", "R", "b", "+r", "rr", "rw", "rbb", "r++", "r+b+", "rb+b", "re", "wx", "a+ " };
    unsigned i;
    for (i = 0; i < sizeof good / sizeof *good; i++) attempt(good[i]);
    eol();
    for (i = 0; i < sizeof bad / sizeof *bad; i++) { attempt(bad[i]); eol(); }
    errno = 0; pd(fdopen(-1, "z") == NULL); pd(errno == EINVAL); eol();
    return 0;
}
