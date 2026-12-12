/* strfmon: formats monetary values into the maxsize bytes at s as `format` says and answers the
   bytes written but the NUL (POSIX.1-2024 strfmon); __yalibc_vstrfmon.c is the account. */
#include "__monetary.h"

ssize_t strfmon(char *restrict s, size_t maxsize, const char *restrict format, ...)
{
    va_list ap;
    ssize_t n;

    va_start(ap, format);
    n = __yalibc_vstrfmon(s, maxsize, format, ap);
    va_end(ap);
    return n;
}
