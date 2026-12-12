// fsync, fdatasync, sync, lockf and posix_fadvise have nothing to do — no write is held back, and a
// lock or advice concerns other processes or the system's own reading — so each answers 0 for a
// descriptor that is open and still fails as its page says: EBADF for one that is not, EINVAL for a
// lockf function or advice that is none, or a negative len, and posix_fadvise, which answers the
// error number and leaves errno alone, ESPIPE for the console. posix_close is close, POSIX_CLOSE_RESTART
// allowed and any other flag EINVAL with the descriptor left open (POSIX.1-2024 fsync, fdatasync,
// sync, lockf, posix_fadvise, posix_close).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
static void e(long r, int want) { pd((int)r); pd(errno == want); errno = 0; }
static void ok(long r) { pd((int)r); pd(errno == 0); errno = 0; }
static void n(int r, int want) { pd(r == want); pd(errno == 0); errno = 0; }
int main(void) {
    int fd = open("f", O_RDWR);
    errno = 0;
    ok(fsync(fd)); ok(fdatasync(fd)); ok(fsync(1)); ok(fdatasync(0)); e(fsync(6), EBADF); e(fdatasync(6), EBADF);
    e(fsync(-1), EBADF); sync(); pd(errno == 0); eol();
    ok(lockf(fd, F_LOCK, 0)); ok(lockf(fd, F_TLOCK, 2)); ok(lockf(fd, F_TEST, 0)); ok(lockf(fd, F_ULOCK, 0));
    e(lockf(fd, 4, 0), EINVAL); e(lockf(fd, -1, 0), EINVAL); e(lockf(6, F_LOCK, 0), EBADF); eol();
    ok(posix_fadvise(fd, 0, 0, POSIX_FADV_NORMAL)); ok(posix_fadvise(fd, 1, 2, POSIX_FADV_NOREUSE));
    ok(posix_fadvise(fd, 0, 0, POSIX_FADV_RANDOM)); ok(posix_fadvise(fd, 0, 0, POSIX_FADV_SEQUENTIAL));
    ok(posix_fadvise(fd, 0, 0, POSIX_FADV_WILLNEED)); ok(posix_fadvise(fd, 0, 0, POSIX_FADV_DONTNEED)); eol();
    n(posix_fadvise(fd, 0, 0, 6), EINVAL); n(posix_fadvise(fd, 0, 0, -1), EINVAL);
    n(posix_fadvise(fd, 0, -1, POSIX_FADV_NORMAL), EINVAL); n(posix_fadvise(6, 0, 0, POSIX_FADV_NORMAL), EBADF);
    n(posix_fadvise(1, 0, 0, POSIX_FADV_NORMAL), ESPIPE); eol();
    ok(posix_close(fd, 0)); e(posix_close(fd, 0), EBADF); fd = open("f", O_RDONLY); e(posix_close(fd, 2), EINVAL);
    ok(posix_close(fd, POSIX_CLOSE_RESTART)); e(posix_close(6, POSIX_CLOSE_RESTART), EBADF); eol();
    return 0;
}
