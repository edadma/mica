// Bitty8's sandbox serves a program's files by relative paths and refuses an absolute one with
// EACCES, 13, and the core tells no working directory. So realpath answers no path here: an absolute
// name is stat's EACCES, a relative one getcwd's ENOSYS, 38 — a file that is there (f) or not. The
// *at functions hand an absolute path on whatever the descriptor is, open or not, so theirs is the
// sandbox's EACCES too, not EBADF or ENOTDIR; readlink's is lstat's. Each line: the answer (N for a
// null pointer), then errno, 7 before each call.
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <sys/stat.h>
#include "test.h"
#include "fd_prelude.h"
static char out[PATH_MAX];
static void rp(const char *name) { char *p; int e; errno = 7; p = realpath(name, out); e = errno; if (p) ps(p); else ps("N"); putchar(' '); pd(e); eol(); }
#define T(call) do { errno = 7; r = (int)(call); pd(r); pd(errno); eol(); } while (0)
int main(void) {
    struct stat s;
    char b[4];
    int r;

    rp("/f"); rp("/missing"); rp("/"); rp("f"); rp("missing"); rp(".");
    T(access("/f", F_OK)); T(faccessat(99, "/f", F_OK, 0)); T(faccessat(0, "/f", R_OK, AT_EACCESS));
    T(fstatat(99, "/f", &s, 0)); T(readlink("/f", b, 4)); T(readlinkat(-1, "/f", b, 4));
    T(unlinkat(99, "/f", 0)); T(renameat(99, "/f", 98, "/g"));
    T(access("f", F_OK));
    return 0;
}
