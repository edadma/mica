/* wcsxfrm_l: wcsxfrm in the locale object locale (POSIX.1-2024 wcsxfrm_l), always the "C" locale,
   where a wide string transforms to itself. */
#include <wchar.h>

size_t wcsxfrm_l(wchar_t *restrict ws1, const wchar_t *restrict ws2, size_t n, locale_t locale)
{
    return wcsxfrm(ws1, ws2, n);
}
