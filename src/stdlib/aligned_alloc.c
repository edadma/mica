/* aligned_alloc: room for size bytes at an address that is a multiple of alignment, freed with free
   (C17 §7.22.3.1, docs/libc.md § Memory allocation). An alignment of 1 is malloc's and any other power
   of two posix_memalign's; size need not be a multiple of it (C17's reading, DR 460). An alignment
   that is not a power of two, 0 among them, is one this implementation does not support, which DR 460
   makes a null pointer, with errno EINVAL; no room is a null pointer with errno ENOMEM (POSIX.1-2024
   aligned_alloc). */
#include <errno.h>
#include <stdlib.h>

void *aligned_alloc(size_t alignment, size_t size)
{
    void *p;
    int e;

    /* Every block is at a multiple of sizeof(void *), so a power of two up to it is malloc's. */
    if (alignment && !(alignment & (alignment - 1)) && alignment <= sizeof(void *))
        return malloc(size);
    e = posix_memalign(&p, alignment, size);
    if (e) {
        errno = e;
        return NULL;
    }
    return p;
}
