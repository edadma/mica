/* iswpunct_l: iswpunct in the locale object locale (POSIX.1-2024 iswpunct_l), always the "C" locale. */
#include <wctype.h>

int iswpunct_l(wint_t wc, locale_t locale)
{
    return iswpunct(wc);
}
