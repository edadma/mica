/* mmap: maps len bytes (POSIX.1-2024). The one mapping there is to give is anonymous memory: with
   MAP_ANONYMOUS, one of MAP_PRIVATE and MAP_SHARED — which one process that never forks cannot tell
   apart — and a prot of PROT_WRITE or PROT_READ | PROT_WRITE it answers len bytes taken up to whole
   pages, zeroed, from the heap (posix_memalign), beginning on a page; addr is a hint and is not
   read, fildes and off are not read. Memory here can always be read and written and nothing can
   take either away: PROT_WRITE alone allows reading too, as it may, while PROT_READ alone and
   PROT_NONE cannot be honoured — mmap may not let a write succeed where PROT_WRITE was not asked
   for, nor any access under PROT_NONE — and are refused with every other prot. Otherwise it
   answers MAP_FAILED with errno: EINVAL for a len of 0, for flags with neither or both of
   MAP_SHARED and MAP_PRIVATE, and for an off that is negative or not a multiple of the page where a
   file is asked for; ENOTSUP for MAP_FIXED and for a prot that is refused; EBADF for a fildes that
   is not open and ENODEV for one that is, no file being of a type mmap supports; ENOMEM where the
   heap has no room. */
#include <sys/mman.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "__mman.h"

void *mmap(void *addr, size_t len, int prot, int flags, int fildes, off_t off)
{
    struct __yalibc_mapping *m;
    struct stat st;
    void *base;
    int share = flags & (MAP_SHARED | MAP_PRIVATE), e = 0;

    (void)addr;
    if (len == 0 || share == 0 || share == (MAP_SHARED | MAP_PRIVATE))
        e = EINVAL;
    else if (flags & MAP_FIXED)
        e = ENOTSUP;
    else if (!(flags & MAP_ANONYMOUS)) {
        if (fstat(fildes, &st) == -1)
            return MAP_FAILED;
        e = off < 0 || off % __YALIBC_PAGE != 0 ? EINVAL : ENODEV;
    } else if (prot != PROT_WRITE && prot != (PROT_READ | PROT_WRITE))
        e = ENOTSUP;
    else if (len > SIZE_MAX - (__YALIBC_PAGE - 1))
        e = ENOMEM;
    if (e != 0) {
        errno = e;
        return MAP_FAILED;
    }
    len += (__YALIBC_PAGE - len % __YALIBC_PAGE) % __YALIBC_PAGE;
    m = malloc(sizeof *m);
    if (m == NULL || posix_memalign(&base, __YALIBC_PAGE, len) != 0) {
        free(m);
        errno = ENOMEM;
        return MAP_FAILED;
    }
    memset(base, 0, len);
    m->base = base;
    m->len = len;
    m->next = __yalibc_mappings;
    __yalibc_mappings = m;
    return base;
}
