/* strnlen: the length of s, or maxlen when no NUL is among its first maxlen bytes, never reading past
   them (POSIX.1-2024 strnlen). */
#include <string.h>

size_t strnlen(const char *s, size_t maxlen)
{
    size_t n = 0;

    while (n < maxlen && s[n])
        n++;
    return n;
}
