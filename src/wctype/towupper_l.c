/* towupper_l: towupper in the locale object locale (POSIX.1-2024 towupper_l), always the "C" locale. */
#include <wctype.h>

wint_t towupper_l(wint_t wc, locale_t locale)
{
    return towupper(wc);
}
