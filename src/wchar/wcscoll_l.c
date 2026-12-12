/* wcscoll_l: wcscoll in the locale object locale (POSIX.1-2024 wcscoll_l), always the "C" locale,
   whose order is wcscmp's. */
#include <wchar.h>

int wcscoll_l(const wchar_t *ws1, const wchar_t *ws2, locale_t locale)
{
    return wcscmp(ws1, ws2);
}
