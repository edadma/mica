/* lfind: the first of the *nelp elements of width bytes at base that compar answers 0 for, the key
   its first argument; NULL when none is (POSIX.1-2024 lfind). */
#include <search.h>
#include <stddef.h>

void *lfind(const void *key, const void *base, size_t *nelp, size_t width,
            int (*compar)(const void *, const void *))
{
    const char *p = base;
    size_t n;

    for (n = *nelp; n; n--, p += width)
        if (!compar(key, p))
            return (void *)p;
    return NULL;
}
