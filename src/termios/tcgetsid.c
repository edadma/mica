/* tcgetsid: the session of which the terminal fildes is the controlling terminal (POSIX.1-2024
   tcgetsid, docs/libc.md § Terminals). The process has no controlling terminal, so no terminal is
   one: it answers -1 each time, errno ENOTTY, or EBADF for an fd that is not open. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

pid_t tcgetsid(int fildes)
{
    if (isatty(fildes))
        errno = ENOTTY;
    return -1;
}
