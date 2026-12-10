/* fileno: the fd of the stream f (POSIX.1-2024 fileno, docs/libc.md § Descriptors) — 0, 1 and 2 for
   stdin, stdout and stderr. A memory stream has none, and answers -1 with errno EBADF. */
#include <errno.h>
#include "__stdio.h"

int fileno(FILE *f)
{
    if (f->fd < 0) {
        errno = EBADF;
        return -1;
    }
    return f->fd;
}
