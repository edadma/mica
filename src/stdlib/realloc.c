/* realloc: the object at p resized to n bytes (C99 §7.20.3.4, docs/libc.md § Memory allocation).
   It shrinks in place, grows in place over the free blocks after it, and otherwise moves, copying
   what fits. realloc(NULL, n) is malloc(n); realloc(p, 0) keeps p with no room. On failure it
   answers NULL with errno ENOMEM and p is untouched. */
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "__heap.h"

void *realloc(void *p, size_t n)
{
    size_t *h, need;
    void *q;

    if (!p)
        return malloc(n);
    if (n > __YALIBC_MOST) {
        errno = ENOMEM;
        return NULL;
    }
    need = __YALIBC_BLOCK(n);
    h = (size_t *)p - 1;

    __yalibc_absorb(h);
    if ((*h & ~__YALIBC_USED) >= need) {
        __yalibc_take(h, need);
        return p;
    }

    /* Here the block, absorbed free space and all, is smaller than n bytes, so all of its payload
       is copied. */
    q = malloc(n);
    if (q) {
        memcpy(q, p, (*h & ~__YALIBC_USED) - __YALIBC_HEAD);
        free(p);
    }
    return q;
}
