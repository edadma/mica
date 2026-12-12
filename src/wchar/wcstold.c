/* wcstold: long double has double's format, so this is wcstod. */
#include <wchar.h>

long double wcstold(const wchar_t *restrict s, wchar_t **restrict end)
{
    return wcstod(s, end);
}
