/* sockatmark: whether a socket is at its out-of-band mark (POSIX.1-2024 sockatmark, docs/libc.md
   § Sockets). No descriptor is a socket here: -1, with errno EBADF for a descriptor that is not open
   and ENOTTY, the page's error for a file that is not a socket, for one that is. */
#include <errno.h>
#include <sys/socket.h>
#include <unistd.h>

int sockatmark(int s)
{
    if (isatty(s) || errno != EBADF)
        errno = ENOTTY;
    return -1;
}
