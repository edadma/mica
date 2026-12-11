/* open_memstream: a stream that writes into memory it takes from malloc and grows (POSIX.1-2024
   open_memstream, docs/libc.md § Memory streams). It writes only, at the position, which starts at 0;
   a write past the end of the contents moves the end, any gap a move left filled with NULs, and the
   contents are always followed by a NUL that is not counted. The buffer and its size are published at
   *bufp and *sizep from the start and after every write, move and close — the size the smaller of the
   position and the length of the contents — so they are as POSIX has them after each fflush and at
   fclose; after fclose the buffer is the caller's to free. Answers the stream, or NULL with errno set:
   EINVAL for a null bufp or sizep, EMFILE when every slot of the table is taken, ENOMEM when malloc
   fails. */
#include <errno.h>
#include <stdlib.h>
#include "__stdio.h"

FILE *open_memstream(char **bufp, size_t *sizep)
{
    struct __yalibc_mem *m;
    unsigned char *base;
    FILE *f;

    if (!bufp || !sizep) {
        errno = EINVAL;
        return NULL;
    }
    f = __yalibc_mem_open(__YALIBC_W);
    if (!f)
        return NULL;
    base = malloc(1);
    if (!base) {
        f->flags = 0;
        return NULL;
    }
    *base = 0;
    m = &__yalibc_mems[f - __yalibc_files];
    m->base = base;
    m->cap = 1;
    m->bufp = bufp;
    m->sizep = sizep;
    m->kind = __YALIBC_MEM_GROW;
    *bufp = (char *)base;
    *sizep = 0;
    return f;
}
