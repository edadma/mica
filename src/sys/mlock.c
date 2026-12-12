/* mlock: keeps the pages of the len bytes at addr in memory (POSIX.1-2024). Memory is never paged
   out, so they are resident already — the guarantee mlock gives — and it answers 0. */
#include <sys/mman.h>

int mlock(const void *addr, size_t len)
{
    (void)addr;
    (void)len;
    return 0;
}
