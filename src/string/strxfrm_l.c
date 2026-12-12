/* strxfrm_l: strxfrm in the locale object locale (POSIX.1-2024 strxfrm_l), always the "C" locale,
   where a string transforms to itself. */
#include <string.h>

size_t strxfrm_l(char *restrict dst, const char *restrict src, size_t n, locale_t locale)
{
    return strxfrm(dst, src, n);
}
