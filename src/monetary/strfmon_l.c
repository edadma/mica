/* strfmon_l: strfmon in the locale object locale (POSIX.1-2024 strfmon_l), always the "C" locale;
   __yalibc_vstrfmon.c is the account. */
#include "__monetary.h"

ssize_t strfmon_l(char *restrict s, size_t maxsize, locale_t locale, const char *restrict format, ...)
{
    va_list ap;
    ssize_t n;

    (void)locale;
    va_start(ap, format);
    n = __yalibc_vstrfmon(s, maxsize, format, ap);
    va_end(ap);
    return n;
}
