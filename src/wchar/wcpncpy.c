/* wcpncpy: n wide characters written into s1 — s2's up to its null one, then null wide characters to
   make up n; answers the first null one written, or s1 + n where s2 is n or longer and none was
   (POSIX.1-2024 wcpncpy). */
#include <wchar.h>

wchar_t *wcpncpy(wchar_t *restrict s1, const wchar_t *restrict s2, size_t n)
{
    size_t i, end;

    for (i = 0; i < n && s2[i]; i++)
        s1[i] = s2[i];
    end = i;
    for (; i < n; i++)
        s1[i] = 0;
    return s1 + end;
}
