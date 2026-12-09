/* strndup: a copy of at most size bytes of s, up to its NUL, and a NUL after them, in memory from
   malloc, or NULL with errno ENOMEM (POSIX.1-2024 strndup). */
#include <stdlib.h>
#include <string.h>

char *strndup(const char *s, size_t size)
{
    size_t n = strnlen(s, size);
    char *d = malloc(n + 1);

    if (d) {
        memcpy(d, s, n);
        d[n] = '\0';
    }
    return d;
}
