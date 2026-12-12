/* posix_memalign: room for size bytes at an address that is a multiple of alignment, stored at
   *memptr, and freed with free (POSIX.1-2024 posix_memalign, docs/libc.md § Memory allocation). Every
   block of the heap is already even, sizeof(void *), so an alignment of 2 is malloc's; a greater one
   mallocs alignment bytes more and, when the payload is not where it must be, gives the bytes before
   the aligned address back as a free block of their own — at least a header, the address and the
   payload being even — and the aligned block's tail as malloc cuts one. Answers 0, or EINVAL for an
   alignment that is not a power of two at least sizeof(void *), or ENOMEM when the heap has no room;
   *memptr and errno are then left as they were. */
#include <errno.h>
#include <stdlib.h>
#include "__heap.h"

int posix_memalign(void **memptr, size_t alignment, size_t size)
{
    int e = errno;
    char *p;
    size_t gap;

    if (alignment < sizeof(void *) || alignment & (alignment - 1))
        return EINVAL;
    if (alignment == sizeof(void *)) {
        p = malloc(size);
    } else {
        p = size > (size_t)-1 - alignment ? NULL : malloc(size + alignment);
        if (p) {
            size_t *h = (size_t *)p - 1;

            gap = (alignment - (size_t)p % alignment) % alignment;
            if (gap) {
                size_t *a = (size_t *)(p + gap) - 1;

                *a = (*h & ~__YALIBC_USED) - gap;
                *h = gap;
                h = a;
                p += gap;
            }
            __yalibc_take(h, __YALIBC_BLOCK(size));
        }
    }
    if (!p) {
        errno = e;
        return ENOMEM;
    }
    *memptr = p;
    return 0;
}
