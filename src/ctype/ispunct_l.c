/* ispunct_l: ispunct in the locale object locale (POSIX.1-2024 ispunct_l), always the "C" locale. */
#include <ctype.h>

int ispunct_l(int c, locale_t locale)
{
    return ispunct(c);
}
