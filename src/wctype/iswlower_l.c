/* iswlower_l: iswlower in the locale object locale (POSIX.1-2024 iswlower_l), always the "C" locale. */
#include <wctype.h>

int iswlower_l(wint_t wc, locale_t locale)
{
    return iswlower(wc);
}
