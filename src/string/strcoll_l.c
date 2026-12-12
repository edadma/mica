/* strcoll_l: strcoll in the locale object locale (POSIX.1-2024 strcoll_l), always the "C" locale,
   whose order is strcmp's. */
#include <string.h>

int strcoll_l(const char *a, const char *b, locale_t locale)
{
    return strcmp(a, b);
}
