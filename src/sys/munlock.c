/* munlock: lets the pages of the len bytes at addr be paged out again (POSIX.1-2024). None ever is;
   it answers 0. */
#include <sys/mman.h>

int munlock(const void *addr, size_t len)
{
    (void)addr;
    (void)len;
    return 0;
}
