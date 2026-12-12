/* posix_madvise: advice on how the len bytes at addr will be used (POSIX.1-2024). No advice changes
   anything — memory is not paged — so each of the five answers 0; any other number answers EINVAL,
   as the return value. */
#include <sys/mman.h>
#include <errno.h>

int posix_madvise(void *addr, size_t len, int advice)
{
    (void)addr;
    (void)len;
    return advice < POSIX_MADV_NORMAL || advice > POSIX_MADV_DONTNEED ? EINVAL : 0;
}
