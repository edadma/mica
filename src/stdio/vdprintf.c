/* vdprintf: vfprintf to the file open at fd (POSIX.1-2024 vdprintf, docs/libc.md § Formatted output).
   The bytes are formed on a stream of this call's own, which no other function sees, and written to
   fd in pieces of its 32-byte buffer; answers their number, or a negative value with errno set when a
   write fails — EBADF for an fd that is not open for writing, a negative one among them. */
#include <errno.h>
#include <string.h>
#include "__stdio.h"

int vdprintf(int fd, const char *format, __yalibc_va_list arg)
{
    unsigned char buf[32];
    FILE f;
    int r;

    if (fd < 0) {
        errno = EBADF;
        return -1;
    }
    memset(&f, 0, sizeof f);
    f.buf = buf;
    f.size = sizeof buf;
    f.fd = fd;
    f.flags = __YALIBC_W;
    r = vfprintf(&f, format, arg);
    if (__yalibc_flush(&f) || r < 0)
        return -1;
    return r;
}
