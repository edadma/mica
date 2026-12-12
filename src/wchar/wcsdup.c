/* wcsdup: a copy of s in memory from malloc, for free to let go; a null pointer, errno as malloc left
   it (ENOMEM), where there is none (POSIX.1-2024 wcsdup). */
#include <stdlib.h>
#include <wchar.h>

wchar_t *wcsdup(const wchar_t *s)
{
    size_t n = wcslen(s) + 1;
    wchar_t *copy = malloc(n * sizeof(wchar_t));

    if (copy)
        wmemcpy(copy, s, n);
    return copy;
}
