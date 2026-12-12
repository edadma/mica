/* tolower_l: tolower in the locale object locale (POSIX.1-2024 tolower_l), always the "C" locale. */
#include <ctype.h>

int tolower_l(int c, locale_t locale)
{
    return tolower(c);
}
