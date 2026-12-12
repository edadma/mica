// access, mkstemp and mkostemp over a program's own _open and _close (sys/b8stubs.h). Where every
// name is taken (EEXIST, 17) mkstemp tries TMP_MAX names and no more, answers -1 with that EEXIST and
// leaves the last name tried, the count having gone on by TMP_MAX; the next call starts after it. A
// name a directory holds (EISDIR, 21) is passed over as one a file holds. Any other error (EACCES,
// 13) ends the call at its first name. mkostemp hands the stub O_RDWR | O_CREAT | O_EXCL (0x26) with
// O_APPEND (0x10) where asked and none of the flags the stub does not know, and mode 0600 (384).
// access opens for reading (0), writing (1) or both (2) with no O_CREAT or O_TRUNC, and where the
// close fails (EIO, 5) answers -1 with its error. Each line: the answer, errno (7 before), the
// template or the flags the stub was given, the opens made.
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/b8stubs.h>
#include "test.h"
#include "fd_prelude.h"
static int opens, fail = EEXIST, dirs, last_flags, last_mode, close_fails;
__b8_word _open(const char *path, __b8_word flags, __b8_word mode) {
    (void)path; opens++; last_flags = flags; last_mode = mode;
    if (dirs) { dirs--; errno = EISDIR; return -1; }
    if (fail) { errno = fail; return -1; }
    return 5;
}
__b8_word _close(__b8_word fd) { (void)fd; if (close_fails) { errno = EIO; return -1; } return 0; }
static char t[16];
static void mk(int flags) { int r; strcpy(t, "tXXXXXX"); opens = 0; errno = 7; r = mkostemp(t, flags); pd(r); pd(errno); ps(t); putchar(' '); pd(opens); pd(last_flags); pd(last_mode); eol(); }
static void ac(int amode) { int r; opens = 0; errno = 7; r = access("f", amode); pd(r); pd(errno); pd(opens); pd(last_flags); eol(); }
int main(void) {
    int r;

    pd(TMP_MAX == 1000); eol();
    strcpy(t, "tXXXXXX"); opens = 0; errno = 7; r = mkstemp(t); pd(r); pd(errno); ps(t); putchar(' '); pd(opens); eol();
    mk(0);
    fail = EACCES; mk(0);
    fail = 0; dirs = 3; mk(0);
    mk(O_APPEND); mk(O_APPEND | O_CLOEXEC | O_SYNC | O_DSYNC | O_RSYNC); mk(O_CLOEXEC);
    ac(F_OK); ac(R_OK); ac(W_OK); ac(R_OK | W_OK); ac(W_OK | X_OK);
    close_fails = 1; ac(F_OK); ac(X_OK);
    return 0;
}
