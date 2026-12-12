/* snprintf: vsnprintf of its arguments (C99 §7.19.6.5). */
#include <stdarg.h>
#include <stdio.h>

int snprintf(char *restrict s, size_t n, const char *restrict format, ...)
{
    va_list ap;
    int r;

    va_start(ap, format);
    r = vsnprintf(s, n, format, ap);
    va_end(ap);
    return r;
}
