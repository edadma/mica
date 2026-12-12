// No file is a symbolic link, so readlink always fails: EINVAL, 22, for a file or a directory that is
// there (POSIX.1-2024 readlink: "The path argument names a file that is not a symbolic link"), ENOENT,
// 2, for a missing one and the empty path, the buffer untouched. readlinkat, fstatat, unlinkat and
// renameat are readlink, stat or lstat, unlink or rmdir, and rename for AT_FDCWD: fstatat gives f's
// status with or without AT_SYMLINK_NOFOLLOW; unlinkat removes g, a second time ENOENT, a directory
// EISDIR, 21, as unlink, and with AT_REMOVEDIR is rmdir, ENOSYS, 38; renameat moves a to b. A flag with
// other bits is EINVAL. A relative path at an open descriptor (3, f's) is ENOTDIR, 20, none being a
// directory, and at one not open EBADF, 9, renameat telling old's before new's; nothing is then
// removed or moved (the .after files). Each line: the answer, errno (7 before), then the status or
// whether the buffer is untouched.
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "stat_prelude.h"
static char buf[8];
static int clean(void) { int i; for (i = 0; i < 8; i++) if (buf[i] != 0x5A) return 0; return 1; }
static void rl(const char *path) { long r; memset(buf, 0x5A, 8); errno = 7; r = readlink(path, buf, 8); pd((int)r); pd(errno); pd(clean()); eol(); }
static void rla(int fd, const char *path) { long r; memset(buf, 0x5A, 8); errno = 7; r = readlinkat(fd, path, buf, 8); pd((int)r); pd(errno); pd(clean()); eol(); }
static void sa(int fd, const char *path, int flag) { struct stat s; int r; fill(&s); errno = 7; r = fstatat(fd, path, &s, flag); pd(r); pd(errno); if (r == 0) pst(&s); else pd(untouched(&s)); eol(); }
static void ua(int fd, const char *path, int flag) { int r; errno = 7; r = unlinkat(fd, path, flag); pd(r); pd(errno); eol(); }
static void ra(int ofd, const char *old, int nfd, const char *new) { int r; errno = 7; r = renameat(ofd, old, nfd, new); pd(r); pd(errno); eol(); }
int main(void) {
    int fd = open("f", O_RDONLY);

    pd(fd); eol();
    rl("f"); rl("d/x"); rl("d"); rl("missing"); rl("");
    rla(AT_FDCWD, "f"); rla(AT_FDCWD, "missing"); rla(fd, "f"); rla(99, "f"); rla(-1, "f");
    sa(AT_FDCWD, "f", 0); sa(AT_FDCWD, "f", AT_SYMLINK_NOFOLLOW); sa(AT_FDCWD, "missing", 0);
    sa(AT_FDCWD, "f", AT_EACCESS); sa(AT_FDCWD, "f", AT_SYMLINK_NOFOLLOW | AT_REMOVEDIR);
    sa(fd, "f", 0); sa(99, "f", 0);
    ua(AT_FDCWD, "g", 0); ua(AT_FDCWD, "g", 0); ua(AT_FDCWD, "d", 0); ua(AT_FDCWD, "d", AT_REMOVEDIR);
    ua(AT_FDCWD, "f", AT_SYMLINK_FOLLOW); ua(AT_FDCWD, "f", AT_REMOVEDIR | AT_EACCESS);
    ua(fd, "f", 0); ua(99, "f", 0); ua(fd, "d", AT_REMOVEDIR);
    ra(AT_FDCWD, "a", AT_FDCWD, "b"); ra(AT_FDCWD, "a", AT_FDCWD, "b");
    ra(fd, "b", AT_FDCWD, "c"); ra(AT_FDCWD, "b", fd, "c"); ra(AT_FDCWD, "b", 99, "c"); ra(99, "b", fd, "c"); ra(fd, "b", 99, "c");
    pd(open("b", O_RDONLY)); eol();
    return 0;
}
