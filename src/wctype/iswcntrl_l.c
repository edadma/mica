/* iswcntrl_l: iswcntrl in the locale object locale (POSIX.1-2024 iswcntrl_l), always the "C" locale. */
#include <wctype.h>

int iswcntrl_l(wint_t wc, locale_t locale)
{
    return iswcntrl(wc);
}
