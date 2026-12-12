/* __yalibc_fd_open: whether fd is open, for the descriptor functions that have nothing else to ask of
   it (docs/libc.md § Descriptors). The _isatty stub answers 1 for a terminal, and 0 with errno EBADF
   for a descriptor that is not open or ENOTTY for any other; an fd past the stubs' word is not open.
   Answers 0 with errno as it was, or -1 with errno EBADF. */
#include <errno.h>
#include "__port.h"
#include "__fd.h"

int __yalibc_fd_open(int fd)
{
    int e = errno;

    if (fd == (__YALIBC_SYS_INT)fd && (_isatty(fd) || errno != EBADF)) {
        errno = e;
        return 0;
    }
    errno = EBADF;
    return -1;
}
