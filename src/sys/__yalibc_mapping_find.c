/* __yalibc_mapping_find: the mappings mmap has given (__mman.h) and how a range of addresses lies
   among them, for munmap, mprotect and msync. The range is the len bytes at addr taken to the end of
   their last page; its ends are compared as unsigned long, so that a range reaching the top of a
   16-bit address space does not wrap. */
#include <stdint.h>
#include "__mman.h"

struct __yalibc_mapping *__yalibc_mappings;

int __yalibc_mapping_find(const void *addr, size_t len, struct __yalibc_mapping ***link)
{
    unsigned long lo = (uintptr_t)addr, hi = lo + len;
    struct __yalibc_mapping **p;

    hi += (__YALIBC_PAGE - hi % __YALIBC_PAGE) % __YALIBC_PAGE;
    for (p = &__yalibc_mappings; *p != NULL; p = &(*p)->next) {
        unsigned long mlo = (uintptr_t)(*p)->base, mhi = mlo + (*p)->len;

        if (lo < mhi && mlo < hi) {
            *link = p;
            if (lo == mlo && hi == mhi)
                return __YALIBC_MAP_WHOLE;
            if (lo >= mlo && hi <= mhi)
                return __YALIBC_MAP_WITHIN;
            return __YALIBC_MAP_ACROSS;
        }
    }
    return __YALIBC_MAP_NONE;
}
