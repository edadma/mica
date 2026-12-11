/* isatty: whether fd is a terminal, through the _isatty stub (POSIX.1-2024 isatty, docs/libc.md
   § Descriptors). Answers 1 for a terminal, else 0 with errno set: ENOTTY for an open fd that is not
   one, a file always, and EBADF for an fd that is not open, one past the stubs' word among them. */
#include <errno.h>
#include <unistd.h>
#include "__port.h"

int isatty(int fd)
{
    if (fd != (__YALIBC_SYS_INT)fd) {
        errno = EBADF;
        return 0;
    }
    return _isatty(fd);
}
