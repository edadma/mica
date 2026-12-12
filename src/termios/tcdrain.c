/* tcdrain: waits until the output written to the terminal fildes has been sent (POSIX.1-2024
   tcdrain, docs/libc.md § Terminals). No system stub reaches a terminal's queues, so it answers -1
   each time: errno EBADF for an fd that is not open, ENOTTY for one that is no terminal, ENOSYS for
   a terminal. */
#include <errno.h>
#include <termios.h>
#include <unistd.h>

int tcdrain(int fildes)
{
    if (isatty(fildes))
        errno = ENOSYS;
    return -1;
}
