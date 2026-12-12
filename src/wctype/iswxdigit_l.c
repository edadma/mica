/* iswxdigit_l: iswxdigit in the locale object locale (POSIX.1-2024 iswxdigit_l), always the "C"
   locale. */
#include <wctype.h>

int iswxdigit_l(wint_t wc, locale_t locale)
{
    return iswxdigit(wc);
}
