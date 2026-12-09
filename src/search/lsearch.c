/* lsearch: lfind's answer, or when there is none the key's width bytes copied after the table's last
   element, *nelp counting it, and the copy answered (POSIX.1-2024 lsearch). The table must have room. */
#include <search.h>
#include <string.h>

void *lsearch(const void *key, void *base, size_t *nelp, size_t width,
              int (*compar)(const void *, const void *))
{
    void *r = lfind(key, base, nelp, width, compar);

    if (!r) {
        r = memcpy((char *)base + *nelp * width, key, width);
        ++*nelp;
    }
    return r;
}
