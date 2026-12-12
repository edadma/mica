/* tcsetpgrp: makes pgid_id the foreground process group of the terminal fildes is (POSIX.1-2024
   tcsetpgrp, docs/libc.md § Terminals). The process has no controlling terminal, so it answers -1
   each time, errno ENOTTY, or EBADF for an fd that is not open. */
#include <errno.h>
#include <unistd.h>

int tcsetpgrp(int fildes, pid_t pgid_id)
{
    (void)pgid_id;
    if (isatty(fildes))
        errno = ENOTTY;
    return -1;
}
