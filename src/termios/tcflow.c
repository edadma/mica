/* tcflow: suspends or restarts the terminal fildes's output or input (POSIX.1-2024 tcflow,
   docs/libc.md § Terminals). No system stub reaches a terminal's flow, so it answers -1 each time:
   errno EBADF for an fd that is not open, ENOTTY for one that is no terminal, and for a terminal
   EINVAL where action is none of TCOOFF, TCOON, TCIOFF and TCION, else ENOSYS. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcflow(int fildes, int action)
{
    if (isatty(fildes))
        errno = action < TCOOFF || action > TCION ? EINVAL : ENOSYS;
    return -1;
}
