/* cfgetospeed: the output speed *termios_p holds (POSIX.1-2024 cfgetospeed, docs/libc.md
   § Terminals). */
#include <termios.h>

speed_t cfgetospeed(const struct termios *termios_p)
{
    return termios_p->c_ospeed;
}
