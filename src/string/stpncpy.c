/* stpncpy: exactly n bytes written at dst — the bytes of src before its NUL, at most n of them, then
   NULs to make up n; answers the first NUL written, or dst + n when none was (POSIX.1-2024 stpncpy). */
#include <string.h>

char *stpncpy(char *restrict dst, const char *restrict src, size_t n)
{
    char *end;

    while (n && *src) {
        *dst++ = *src++;
        n--;
    }
    end = dst;
    while (n--)
        *dst++ = '\0';
    return end;
}
