/* fprintf: vfprintf of its arguments (C99 §7.19.6.1). */
#include <stdarg.h>
#include <stdio.h>

int fprintf(FILE *restrict f, const char *restrict format, ...)
{
    va_list ap;
    int n;

    va_start(ap, format);
    n = vfprintf(f, format, ap);
    va_end(ap);
    return n;
}
