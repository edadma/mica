/* towctrans_l: towctrans in the locale object locale (POSIX.1-2024 towctrans_l), always the "C"
   locale; desc is wctrans's or wctrans_l's answer, which are the same numbers. */
#include <wctype.h>

wint_t towctrans_l(wint_t wc, wctrans_t desc, locale_t locale)
{
    return towctrans(wc, desc);
}
