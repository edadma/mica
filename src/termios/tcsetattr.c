/* tcsetattr: sets the modes of the terminal fildes is from *termios_p (POSIX.1-2024 tcsetattr,
   docs/libc.md § Terminals). No system stub sets a terminal's modes, so it answers -1 each time:
   errno EBADF for an fd that is not open, ENOTTY for one that is no terminal, and for a terminal
   EINVAL where optional_actions is none of TCSANOW, TCSADRAIN and TCSAFLUSH, else ENOSYS. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcsetattr(int fildes, int optional_actions, const struct termios *termios_p)
{
    (void)termios_p;
    if (isatty(fildes))
        errno = optional_actions < TCSANOW || optional_actions > TCSAFLUSH ? EINVAL : ENOSYS;
    return -1;
}
