// access says whether a file is there and may be read or written, 0 with errno left as it was, 7; no
// file is executable, so X_OK of one, alone or with others, is -1 with EACCES, 13. A missing file and
// the empty path are ENOENT, 2, whatever is asked, and W_OK neither makes a missing file nor empties
// one that is there (the .after files). A directory is there and can be read and searched: 0 for F_OK,
// R_OK and X_OK; whether it can be written is not told, EISDIR, 21. An amode with other bits is
// EINVAL, 22. faccessat is access for AT_FDCWD, with AT_EACCESS or without; another flag is EINVAL; a
// relative path at an open descriptor is ENOTDIR, 20, none being a directory, and at one not open
// EBADF, 9. No call leaves a descriptor open: the opens answer 3 and 4. Each line: the answer, errno.
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include "test.h"
#include "fd_prelude.h"
static void a(const char *path, int amode) { int r; errno = 7; r = access(path, amode); pd(r); pd(errno); eol(); }
static void fa(int fd, const char *path, int amode, int flag) { int r; errno = 7; r = faccessat(fd, path, amode, flag); pd(r); pd(errno); eol(); }
int main(void) {
    int fd;

    a("f", F_OK); a("f", R_OK); a("f", W_OK); a("f", R_OK | W_OK);
    a("f", X_OK); a("f", R_OK | X_OK); a("f", R_OK | W_OK | X_OK);
    a("d/x", F_OK);
    a("missing", F_OK); a("missing", R_OK); a("missing", W_OK); a("missing", X_OK); a("d/missing", R_OK | W_OK);
    a("", F_OK);
    a("d", F_OK); a("d", R_OK); a("d", X_OK); a("d", R_OK | X_OK); a("d", W_OK); a("d", R_OK | W_OK);
    a("f", 8); a("f", -1); a("missing", 8);
    fd = open("f", O_RDONLY); pd(fd); eol();
    fa(AT_FDCWD, "f", R_OK | W_OK, 0); fa(AT_FDCWD, "f", F_OK, AT_EACCESS); fa(AT_FDCWD, "f", X_OK, AT_EACCESS);
    fa(AT_FDCWD, "missing", F_OK, 0);
    fa(AT_FDCWD, "f", F_OK, AT_SYMLINK_NOFOLLOW); fa(AT_FDCWD, "f", F_OK, AT_EACCESS | AT_REMOVEDIR);
    fa(fd, "f", F_OK, 0); fa(0, "f", F_OK, 0);
    fa(99, "f", F_OK, 0); fa(-1, "f", F_OK, 0); fa(fd, "", F_OK, 0);
    fa(99, "f", F_OK, 2);
    pd(open("f", O_RDONLY)); eol();
    return 0;
}
