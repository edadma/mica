/* msync: writes the len bytes at addr to the file they map (POSIX.1-2024). Every mapping is
   anonymous memory, with nothing to write and no other mapping to invalidate, so pages of one mapping
   mmap gave answer 0. It answers -1 with errno EINVAL for an addr that is not a multiple of the page
   and for flags with both MS_ASYNC and MS_SYNC or a bit that is no flag, and ENOMEM for a range that
   is not all within one mapping. */
#include <sys/mman.h>
#include <errno.h>
#include <stdint.h>
#include "__mman.h"

int msync(void *addr, size_t len, int flags)
{
    struct __yalibc_mapping **link;

    if ((uintptr_t)addr % __YALIBC_PAGE != 0 || (flags & ~(MS_ASYNC | MS_INVALIDATE | MS_SYNC)) != 0 ||
        (flags & (MS_ASYNC | MS_SYNC)) == (MS_ASYNC | MS_SYNC)) {
        errno = EINVAL;
        return -1;
    }
    if (len != 0 && !__YALIBC_MAP_INSIDE(__yalibc_mapping_find(addr, len, &link))) {
        errno = ENOMEM;
        return -1;
    }
    return 0;
}
