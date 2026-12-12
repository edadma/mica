/* isgraph_l: isgraph in the locale object locale (POSIX.1-2024 isgraph_l), always the "C" locale. */
#include <ctype.h>

int isgraph_l(int c, locale_t locale)
{
    return isgraph(c);
}
