/* memccpy: bytes copied from src to dst up to and including the first (unsigned char)c, at most n of
   them; answers the byte after the copy of c in dst, or NULL when c is not among the n bytes
   (POSIX.1-2024 memccpy). */
#include <string.h>

void *memccpy(void *restrict dst, const void *restrict src, int c, size_t n)
{
    unsigned char *d = dst;
    const unsigned char *s = src;

    while (n--)
        if ((*d++ = *s++) == (unsigned char)c)
            return d;
    return NULL;
}
