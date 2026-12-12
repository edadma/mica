/* iswctype_l: iswctype in the locale object locale (POSIX.1-2024 iswctype_l), always the "C" locale;
   desc is wctype's or wctype_l's answer, which are the same numbers. */
#include <wctype.h>

int iswctype_l(wint_t wc, wctype_t desc, locale_t locale)
{
    return iswctype(wc, desc);
}
