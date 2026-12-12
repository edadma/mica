/* iswupper_l: iswupper in the locale object locale (POSIX.1-2024 iswupper_l), always the "C" locale. */
#include <wctype.h>

int iswupper_l(wint_t wc, locale_t locale)
{
    return iswupper(wc);
}
