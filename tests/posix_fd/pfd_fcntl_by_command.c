// fcntl by command: the lock commands succeed, F_GETLK and F_OFD_GETLK saying the section is free
// (l_type F_UNLCK, the rest of the lock untouched) and the setting ones changing nothing, since a lock
// excludes other processes only; F_GETOWN is 0 and F_GETOWN_EX process 0, and neither owner can be
// set, EINVAL; the commands on descriptor flags, file status flags and duplication are ENOSYS; a
// command that is none of fcntl.h's is EINVAL; and an fd that is not open is EBADF before any of it
// (POSIX.1-2024 fcntl).
#include "test.h"
#include "fd_prelude.h"
#include <errno.h>
#include <fcntl.h>
static void e(long r, int want) { pd((int)r); pd(errno == want); errno = 0; }
static void ok(long r) { pd((int)r); pd(errno == 0); errno = 0; }
int main(void) {
    struct flock l;
    struct f_owner_ex o;
    l.l_type = F_WRLCK; l.l_whence = SEEK_SET; l.l_start = 0; l.l_len = 0; l.l_pid = 9;
    errno = 0;
    ok(fcntl(1, F_GETLK, &l)); pd(l.l_type == F_UNLCK); pd(l.l_pid); l.l_type = F_RDLCK;
    ok(fcntl(1, F_OFD_GETLK, &l)); pd(l.l_type == F_UNLCK); eol();
    l.l_type = F_WRLCK;
    ok(fcntl(1, F_SETLK, &l)); ok(fcntl(1, F_SETLKW, &l)); ok(fcntl(1, F_OFD_SETLK, &l)); ok(fcntl(1, F_OFD_SETLKW, &l));
    pd(l.l_type == F_WRLCK); eol();
    o.type = 7; o.pid = 7;
    ok(fcntl(1, F_GETOWN)); ok(fcntl(1, F_GETOWN_EX, &o)); pd(o.type == F_OWNER_PID); pd(o.pid);
    e(fcntl(1, F_SETOWN, 1), EINVAL); e(fcntl(1, F_SETOWN_EX, &o), EINVAL); eol();
    e(fcntl(1, F_DUPFD, 3), ENOSYS); e(fcntl(1, F_DUPFD_CLOEXEC, 3), ENOSYS); e(fcntl(1, F_DUPFD_CLOFORK, 3), ENOSYS);
    e(fcntl(1, F_GETFD), ENOSYS); e(fcntl(1, F_SETFD, FD_CLOEXEC), ENOSYS); e(fcntl(1, F_GETFL), ENOSYS);
    e(fcntl(1, F_SETFL, O_APPEND), ENOSYS); eol();
    e(fcntl(1, 17), EINVAL); e(fcntl(1, -1), EINVAL); e(fcntl(6, F_GETFD), EBADF); e(fcntl(-1, F_GETLK, &l), EBADF);
    e(fcntl(6, 17), EBADF); eol();
    return 0;
}
