/* strftime_l: strftime in the locale object locale (POSIX.1-2024 strftime_l), always the "C" locale. */
#include <time.h>

size_t strftime_l(char *restrict s, size_t maxsize, const char *restrict format,
                  const struct tm *restrict timeptr, locale_t locale)
{
    return strftime(s, maxsize, format, timeptr);
}
