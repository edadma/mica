/* iswalpha_l: iswalpha in the locale object locale (POSIX.1-2024 iswalpha_l), always the "C" locale. */
#include <wctype.h>

int iswalpha_l(wint_t wc, locale_t locale)
{
    return iswalpha(wc);
}
