/* dprintf: fprintf to the file open at fd (POSIX.1-2024 dprintf, docs/libc.md § Formatted output);
   answers what vdprintf does. */
#include <stdarg.h>
#include <stdio.h>

int dprintf(int fd, const char *format, ...)
{
    va_list ap;
    int r;

    va_start(ap, format);
    r = vdprintf(fd, format, ap);
    va_end(ap);
    return r;
}
