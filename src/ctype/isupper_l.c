/* isupper_l: isupper in the locale object locale (POSIX.1-2024 isupper_l), always the "C" locale. */
#include <ctype.h>

int isupper_l(int c, locale_t locale)
{
    return isupper(c);
}
