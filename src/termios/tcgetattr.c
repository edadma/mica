/* tcgetattr: the modes of the terminal fildes is, into *termios_p (POSIX.1-2024 tcgetattr,
   docs/libc.md § Terminals). No system stub reads a terminal's modes, so it answers -1 each time,
   *termios_p untouched: errno EBADF for an fd that is not open, ENOTTY for one that is no terminal,
   ENOSYS for a terminal. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcgetattr(int fildes, struct termios *termios_p)
{
    (void)termios_p;
    if (isatty(fildes))
        errno = ENOSYS;
    return -1;
}
