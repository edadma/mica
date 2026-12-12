/* lockf: a lock on the size bytes after the file offset of fd taken (F_LOCK, F_TLOCK), dropped
   (F_ULOCK) or looked for (F_TEST) (POSIX.1-2024 lockf, docs/libc.md § Descriptors). A lock excludes
   other processes only, and there are none: each function answers 0, F_TEST saying the section is
   free. -1 with errno EBADF for an fd that is not open, EINVAL for another function. */
#include <errno.h>
#include <unistd.h>
#include "__fd.h"

int lockf(int fd, int function, off_t size)
{
    (void)size;
    if (__yalibc_fd_open(fd))
        return -1;
    if (function != F_ULOCK && function != F_LOCK && function != F_TLOCK && function != F_TEST) {
        errno = EINVAL;
        return -1;
    }
    return 0;
}
