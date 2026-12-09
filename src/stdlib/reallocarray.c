/* reallocarray: realloc of ptr to nelem elements of elsize bytes, or NULL with errno ENOMEM and ptr
   untouched when nelem × elsize passes what a size_t counts (POSIX.1-2024 reallocarray). */
#include <errno.h>
#include <stdlib.h>

void *reallocarray(void *ptr, size_t nelem, size_t elsize)
{
    if (elsize && nelem > (size_t)-1 / elsize) {
        errno = ENOMEM;
        return NULL;
    }
    return realloc(ptr, nelem * elsize);
}
