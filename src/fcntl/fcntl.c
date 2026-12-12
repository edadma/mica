/* fcntl: a command on the file open at fd (POSIX.1-2024 fcntl, docs/libc.md § Descriptors). Answers
   -1 with errno EBADF for an fd that is not open, and then by command:

   F_GETLK, F_OFD_GETLK      0, the lock's l_type made F_UNLCK: a lock excludes other processes only,
                             and there are none, so none ever blocks the one described
   F_SETLK, F_SETLKW,
   F_OFD_SETLK, F_OFD_SETLKW 0, for the same reason
   F_GETOWN                  0: no process receives the descriptor's signals
   F_GETOWN_EX               0, the owner written as process 0
   F_SETOWN, F_SETOWN_EX     -1, EINVAL: no process or group can be named as the owner
   F_DUPFD, F_DUPFD_CLOEXEC,
   F_DUPFD_CLOFORK, F_GETFD,
   F_SETFD, F_GETFL, F_SETFL -1, ENOSYS: the system keeps no descriptor flags, does not tell how a
                             file was opened and cannot duplicate a descriptor
   any other                 -1, EINVAL */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include "__fd.h"

int fcntl(int fd, int cmd, ...)
{
    va_list ap;

    if (__yalibc_fd_open(fd))
        return -1;
    switch (cmd) {
    case F_GETLK:
    case F_OFD_GETLK:
        va_start(ap, cmd);
        va_arg(ap, struct flock *)->l_type = F_UNLCK;
        va_end(ap);
        return 0;
    case F_GETOWN_EX: {
        struct f_owner_ex *o;

        va_start(ap, cmd);
        o = va_arg(ap, struct f_owner_ex *);
        va_end(ap);
        o->type = F_OWNER_PID;
        o->pid = 0;
        return 0;
    }
    case F_SETLK:
    case F_SETLKW:
    case F_OFD_SETLK:
    case F_OFD_SETLKW:
    case F_GETOWN:
        return 0;
    case F_DUPFD:
    case F_DUPFD_CLOEXEC:
    case F_DUPFD_CLOFORK:
    case F_GETFD:
    case F_SETFD:
    case F_GETFL:
    case F_SETFL:
        errno = ENOSYS;
        return -1;
    }
    errno = EINVAL;
    return -1;
}
