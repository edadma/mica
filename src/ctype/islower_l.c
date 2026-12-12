/* islower_l: islower in the locale object locale (POSIX.1-2024 islower_l), always the "C" locale. */
#include <ctype.h>

int islower_l(int c, locale_t locale)
{
    return islower(c);
}
