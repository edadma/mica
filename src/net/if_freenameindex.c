/* if_freenameindex: free the array if_nameindex returned (POSIX.1-2024 if_freenameindex, docs/libc.md
   § Sockets), one block with its names. */
#include <net/if.h>
#include <stdlib.h>

void if_freenameindex(struct if_nameindex *ptr)
{
    free(ptr);
}
