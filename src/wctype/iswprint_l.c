/* iswprint_l: iswprint in the locale object locale (POSIX.1-2024 iswprint_l), always the "C" locale. */
#include <wctype.h>

int iswprint_l(wint_t wc, locale_t locale)
{
    return iswprint(wc);
}
