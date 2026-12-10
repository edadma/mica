// stat and lstat of a file give what fstat of it open gives (a regular file, its size and blocks),
// answering 0 with errno left as it was, 7; lstat is stat, no file being a symbolic link. A missing
// file, a missing one in a directory and the empty path are -1 with ENOENT (POSIX.1-2024 stat), the
// buffer untouched. Neither leaves an fd open: the next open answers 3, the lowest free. Each line:
// the answer, errno, then the status or whether the buffer is untouched.
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "stat_prelude.h"
static void show(int r, const struct stat *s) { pd(r); pd(errno); if (r == 0) pst(s); else pd(untouched(s)); eol(); }
static void st(const char *path) { struct stat s; fill(&s); errno = 7; show(stat(path, &s), &s); }
static void lst(const char *path) { struct stat s; fill(&s); errno = 7; show(lstat(path, &s), &s); }
int main(void) {
    st("f"); lst("f");
    st("d/x"); lst("d/x");
    st("missing"); lst("missing");
    st("d/missing"); lst("d/missing");
    st(""); lst("");
    pd(open("f", O_RDONLY)); eol();
    return 0;
}
