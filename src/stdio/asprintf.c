/* asprintf: vasprintf of its arguments (POSIX.1-2024 asprintf). */
#include <stdarg.h>
#include <stdio.h>

int asprintf(char **restrict ptr, const char *restrict format, ...)
{
    va_list ap;
    int r;

    va_start(ap, format);
    r = vasprintf(ptr, format, ap);
    va_end(ap);
    return r;
}
