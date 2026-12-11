/* write: up to nbyte bytes of buf to the file open at fd, through the _write stub (POSIX.1-2024 write,
   docs/libc.md § Descriptors). Answers the bytes written, 0 for a count of 0 on an fd open for
   writing, or -1 with errno set: EBADF for an fd not open for writing, one past the stubs' word among
   them. A count past the word's largest positive value asks for that many, so the answer is never
   negative. */
#include <errno.h>
#include <unistd.h>
#include "__port.h"

ssize_t write(int fd, const void *buf, size_t n)
{
    if (fd != (__YALIBC_SYS_INT)fd) {
        errno = EBADF;
        return -1;
    }
    if (n > (__YALIBC_SYS_UINT)-1 >> 1)
        n = (__YALIBC_SYS_UINT)-1 >> 1;
    return _write(fd, buf, n);
}
