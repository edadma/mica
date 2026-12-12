/* cfsetospeed: sets the output speed *termios_p holds and answers 0, or answers -1 with errno EINVAL,
   *termios_p untouched, for a speed that is none of termios.h's B0 to B38400 (POSIX.1-2024
   cfsetospeed, docs/libc.md § Terminals). */
#include <errno.h>
#include <termios.h>

int cfsetospeed(struct termios *termios_p, speed_t speed)
{
    if (speed > B38400) {
        errno = EINVAL;
        return -1;
    }
    termios_p->c_ospeed = speed;
    return 0;
}
