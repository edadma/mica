/* towlower_l: towlower in the locale object locale (POSIX.1-2024 towlower_l), always the "C" locale. */
#include <wctype.h>

wint_t towlower_l(wint_t wc, locale_t locale)
{
    return towlower(wc);
}
