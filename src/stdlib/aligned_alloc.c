/* aligned_alloc: room for size bytes at an address that is a multiple of alignment, freed with free
   (C17 §7.22.3.1). A power of two up to the heap's unit is malloc's and any
   greater one posix_memalign's; size need not be a multiple of it (C17's reading, DR 460). An alignment
   that is not a power of two, 0 among them, is one this implementation does not support, which DR 460
   makes a null pointer, with errno EINVAL; no room is a null pointer with errno ENOMEM (POSIX.1-2024
   aligned_alloc). */
#include <errno.h>
#include <stdlib.h>
#include "__heap.h"

void *aligned_alloc(size_t alignment, size_t size)
{
    void *p;
    int e;

    /* Every payload is at a multiple of the heap's unit, so a power of two up to it is malloc's; one
       between the unit and sizeof(void *), where a pointer is larger than the unit, is served at
       sizeof(void *), the least posix_memalign takes. */
    if (alignment && !(alignment & (alignment - 1))) {
        if (alignment <= __YALIBC_HEAD)
            return malloc(size);
        if (alignment < sizeof(void *))
            alignment = sizeof(void *);
    }
    e = posix_memalign(&p, alignment, size);
    if (e) {
        errno = e;
        return NULL;
    }
    return p;
}
