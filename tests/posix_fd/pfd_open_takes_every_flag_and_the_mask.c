// open takes every flag fcntl.h defines: those that ask for what is already so here (O_CLOEXEC,
// O_CLOFORK, O_NOCTTY, O_NOFOLLOW, O_NONBLOCK, O_SYNC, O_DSYNC, O_RSYNC, O_TTY_INIT) open the file as
// if they were absent; O_DIRECTORY fails with ENOTDIR for a file, which is left as it was and not left
// open, and with open's own errno for a path that does not open. openat is open for AT_FDCWD, and for
// any other fd with a relative path ENOTDIR, or EBADF where the fd is not open; an absolute path
// ignores the fd. umask answers the mask before and keeps the permission bits of the new one, and
// open, openat and creat take them off the mode of a file they create (POSIX.1-2024 open, openat,
// umask, creat).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
static void e(long r, int want) { pd((int)r); pd(errno == want); errno = 0; }
// Whether the file just created at p, mode 0600 less the mask, can be opened for writing again: not
// when the mask took its write bit, EACCES.
static void mode(int fd, const char *p) {
    int w;
    close(fd); w = open(p, O_WRONLY); pd(w >= 0); pd(w >= 0 ? errno == 0 : errno == EACCES);
    if (w >= 0) close(w);
    errno = 0;
}
int main(void) {
    char b[4];
    int fd, r;
    errno = 0;
    fd = open("f", O_RDONLY | O_CLOEXEC | O_CLOFORK | O_NOCTTY | O_NOFOLLOW | O_NONBLOCK | O_SYNC | O_DSYNC | O_RSYNC | O_TTY_INIT);
    pd(fd); pd(errno == 0); pd((int)read(fd, b, 4)); close(fd); eol();
    e(open("f", O_RDONLY | O_DIRECTORY), ENOTDIR); e(open("nope", O_RDONLY | O_DIRECTORY), ENOENT);
    e(open("f", O_WRONLY | O_TRUNC | O_DIRECTORY), ENOTDIR); fd = open("f", O_RDONLY); pd(fd); pd((int)read(fd, b, 4));
    close(fd); eol();
    fd = openat(AT_FDCWD, "f", O_RDONLY | O_CLOEXEC); pd(fd); pd(errno == 0); e(openat(fd, "f", O_RDONLY), ENOTDIR);
    e(openat(6, "f", O_RDONLY), EBADF); e(openat(AT_FDCWD, "nope", O_RDONLY), ENOENT);
    e(openat(AT_FDCWD, "f", O_RDONLY | O_DIRECTORY), ENOTDIR);
    r = openat(6, "/f", O_RDONLY); pd(r); pd(errno != 0 && errno != EBADF && errno != ENOTDIR); errno = 0; close(fd); eol();
    pu(umask(022)); pu(umask(07777)); pu(umask(0277)); pd(errno == 0); eol();
    mode(open("m", O_WRONLY | O_CREAT | O_EXCL, 0600), "m"); mode(openat(AT_FDCWD, "n", O_WRONLY | O_CREAT | O_EXCL, 0600), "n");
    mode(creat("k", 0600), "k"); pu(umask(0)); mode(open("c", O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600), "c");
    mode(creat("d", 0600), "d");
    eol();
    pd(unlink("m")); pd(unlink("n")); pd(unlink("k")); pd(unlink("c")); pd(unlink("d")); eol();
    return 0;
}
