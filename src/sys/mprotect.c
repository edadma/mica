/* mprotect: changes the accesses the len bytes at addr allow (POSIX.1-2024). Memory here can always
   be read and written and nothing can take either away, so PROT_READ | PROT_WRITE, or PROT_WRITE
   alone (which may allow reading too), on pages of one mapping mmap gave answers 0 and changes
   nothing. It answers -1 with errno EINVAL for an addr that is not a multiple of the page, ENOMEM
   for a range that is not all within one mapping (a len of 0 names no page and is within any), and
   ENOTSUP for any other prot: PROT_READ alone and PROT_NONE would have to stop a write, which
   nothing here can. */
#include <sys/mman.h>
#include <errno.h>
#include <stdint.h>
#include "__mman.h"

int mprotect(void *addr, size_t len, int prot)
{
    struct __yalibc_mapping **link;
    int e = 0;

    if ((uintptr_t)addr % __YALIBC_PAGE != 0)
        e = EINVAL;
    else if (len != 0 && !__YALIBC_MAP_INSIDE(__yalibc_mapping_find(addr, len, &link)))
        e = ENOMEM;
    else if (prot != PROT_WRITE && prot != (PROT_READ | PROT_WRITE))
        e = ENOTSUP;
    if (e == 0)
        return 0;
    errno = e;
    return -1;
}
