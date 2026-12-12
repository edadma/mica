/* strcasecmp_l: strcasecmp in the locale object locale (POSIX.1-2024 strcasecmp_l), always the "C"
   locale. */
#include <strings.h>

int strcasecmp_l(const char *s1, const char *s2, locale_t locale)
{
    return strcasecmp(s1, s2);
}
