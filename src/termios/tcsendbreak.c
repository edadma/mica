/* tcsendbreak: sends a break on the terminal fildes is (POSIX.1-2024 tcsendbreak, docs/libc.md
   § Terminals). No system stub reaches a terminal's line, so it answers -1 each time: errno EBADF
   for an fd that is not open, ENOTTY for one that is no terminal, ENOSYS for a terminal. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcsendbreak(int fildes, int duration)
{
    (void)duration;
    if (isatty(fildes))
        errno = ENOSYS;
    return -1;
}
