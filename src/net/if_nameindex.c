/* if_nameindex: every network interface's index and name (POSIX.1-2024 if_nameindex, docs/libc.md
   § Sockets). The core has no interface: the array, from malloc, holds only its ending entry, an
   index of 0 and a null name. A null pointer with errno ENOBUFS where there is no memory for it. */
#include <errno.h>
#include <net/if.h>
#include <stdlib.h>

struct if_nameindex *if_nameindex(void)
{
    struct if_nameindex *list = malloc(sizeof *list);

    if (list == NULL) {
        errno = ENOBUFS;
        return NULL;
    }
    list->if_index = 0;
    list->if_name = NULL;
    return list;
}
