/* wctrans_l: wctrans in the locale object locale (POSIX.1-2024 wctrans_l), always the "C" locale: the
   number of the mapping property names, 0 for a name that is no mapping's. */
#include <wctype.h>

wctrans_t wctrans_l(const char *property, locale_t locale)
{
    return wctrans(property);
}
