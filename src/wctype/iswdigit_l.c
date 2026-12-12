/* iswdigit_l: iswdigit in the locale object locale (POSIX.1-2024 iswdigit_l), always the "C" locale. */
#include <wctype.h>

int iswdigit_l(wint_t wc, locale_t locale)
{
    return iswdigit(wc);
}
