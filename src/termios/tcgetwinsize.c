/* tcgetwinsize: the size of the terminal fildes is, into *winsize_p (POSIX.1-2024 tcgetwinsize,
   docs/libc.md § Terminals). No system stub reads a terminal's size, so it answers -1 each time,
   *winsize_p untouched: errno EBADF for an fd that is not open, ENOTTY for one that is no terminal,
   ENOSYS for a terminal. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcgetwinsize(int fildes, struct winsize *winsize_p)
{
    (void)winsize_p;
    if (isatty(fildes))
        errno = ENOSYS;
    return -1;
}
