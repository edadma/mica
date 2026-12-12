/* munmap: unmaps the len bytes at addr, taken to the end of their last page (POSIX.1-2024). A range
   that is exactly one mapping mmap gave is given back to the heap, and one that touches no mapping
   has no effect; both answer 0. It answers -1 with errno EINVAL for a len of 0, an addr that is not a
   multiple of the page, and a range that is part of a mapping or reaches past one: the heap takes a
   mapping back whole or not at all. */
#include <sys/mman.h>
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include "__mman.h"

int munmap(void *addr, size_t len)
{
    struct __yalibc_mapping **link, *m;

    if (len != 0 && (uintptr_t)addr % __YALIBC_PAGE == 0)
        switch (__yalibc_mapping_find(addr, len, &link)) {
        case __YALIBC_MAP_NONE:
            return 0;
        case __YALIBC_MAP_WHOLE:
            m = *link;
            *link = m->next;
            free(m->base);
            free(m);
            return 0;
        }
    errno = EINVAL;
    return -1;
}
