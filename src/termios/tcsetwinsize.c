/* tcsetwinsize: sets the size of the terminal fildes is from *winsize_p (POSIX.1-2024 tcsetwinsize,
   docs/libc.md § Terminals). No system stub sets a terminal's size, so it answers -1 each time:
   errno EBADF for an fd that is not open, ENOTTY for one that is no terminal, ENOSYS for a
   terminal. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcsetwinsize(int fildes, const struct winsize *winsize_p)
{
    (void)winsize_p;
    if (isatty(fildes))
        errno = ENOSYS;
    return -1;
}
