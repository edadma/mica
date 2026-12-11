/* read: up to nbyte bytes from the file open at fd into buf, through the _read stub (POSIX.1-2024 read,
   docs/libc.md § Descriptors). Answers the bytes read, fewer at the end of the file and 0 there, or
   -1 with errno set: EBADF for an fd not open for reading, one past the stubs' word among them. A
   count past the word's largest positive value asks for that many, so the answer is never negative. */
#include <errno.h>
#include <unistd.h>
#include "__port.h"

ssize_t read(int fd, void *buf, size_t n)
{
    if (fd != (__YALIBC_SYS_INT)fd) {
        errno = EBADF;
        return -1;
    }
    if (n > (__YALIBC_SYS_UINT)-1 >> 1)
        n = (__YALIBC_SYS_UINT)-1 >> 1;
    return _read(fd, buf, n);
}
