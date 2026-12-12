/* wcscasecmp_l: compares ws1 and ws2 ignoring case in the locale object locale (POSIX.1-2024
   wcscasecmp_l), always the "C" locale: wcsncasecmp_l with no limit on the length. */
#include <wchar.h>

int wcscasecmp_l(const wchar_t *ws1, const wchar_t *ws2, locale_t locale)
{
    return wcsncasecmp_l(ws1, ws2, (size_t)-1, locale);
}
