/* iswspace_l: iswspace in the locale object locale (POSIX.1-2024 iswspace_l), always the "C" locale. */
#include <wctype.h>

int iswspace_l(wint_t wc, locale_t locale)
{
    return iswspace(wc);
}
