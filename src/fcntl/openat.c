/* openat: open, with a relative path taken from the directory open at fd (POSIX.1-2024 openat,
   docs/libc.md § Descriptors). AT_FDCWD or an absolute path is open itself. No descriptor here is a
   directory's, so any other fd fails: -1 with errno EBADF where it is not open, else ENOTDIR. */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include "__fd.h"

int openat(int fd, const char *path, int oflag, ...)
{
    va_list ap;
    mode_t mode = 0;

    if (fd != AT_FDCWD && path[0] != '/') {
        if (__yalibc_fd_open(fd) == 0)
            errno = ENOTDIR;
        return -1;
    }
    if (oflag & O_CREAT) {
        va_start(ap, oflag);
        mode = va_arg(ap, mode_t);
        va_end(ap);
    }
    return open(path, oflag, mode);
}
