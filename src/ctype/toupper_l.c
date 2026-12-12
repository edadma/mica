/* toupper_l: toupper in the locale object locale (POSIX.1-2024 toupper_l), always the "C" locale. */
#include <ctype.h>

int toupper_l(int c, locale_t locale)
{
    return toupper(c);
}
