/* hcreate: hsearch's table, room for exactly nel entries (one when nel is 0), every one empty, from
   calloc; answers nonzero, or 0 with errno ENOMEM when there is no memory for it and 0 when a table
   already exists, that one kept (POSIX.1-2024 hcreate). */
#include <stdlib.h>
#include "__search.h"

ENTRY *__mica_htab;
size_t __mica_hsize;

int hcreate(size_t nel)
{
    if (__mica_htab)
        return 0;
    if (!nel)
        nel = 1;
    if (!(__mica_htab = calloc(nel, sizeof(ENTRY))))
        return 0;
    __mica_hsize = nel;
    return 1;
}
