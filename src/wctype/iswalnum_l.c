/* iswalnum_l: iswalnum in the locale object locale (POSIX.1-2024 iswalnum_l), always the "C" locale. */
#include <wctype.h>

int iswalnum_l(wint_t wc, locale_t locale)
{
    return iswalnum(wc);
}
