/* iswblank_l: iswblank in the locale object locale (POSIX.1-2024 iswblank_l), always the "C" locale. */
#include <wctype.h>

int iswblank_l(wint_t wc, locale_t locale)
{
    return iswblank(wc);
}
