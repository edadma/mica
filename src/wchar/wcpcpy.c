/* wcpcpy: s2 copied into s1 with its null wide character; answers where that null one was written
   (POSIX.1-2024 wcpcpy). */
#include <wchar.h>

wchar_t *wcpcpy(wchar_t *restrict s1, const wchar_t *restrict s2)
{
    while ((*s1 = *s2++) != 0)
        s1++;
    return s1;
}
