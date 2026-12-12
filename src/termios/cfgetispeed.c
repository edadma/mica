/* cfgetispeed: the input speed *termios_p holds (POSIX.1-2024 cfgetispeed, docs/libc.md
   § Terminals). */
#include <termios.h>

speed_t cfgetispeed(const struct termios *termios_p)
{
    return termios_p->c_ispeed;
}
