/* if_indextoname: the name of the interface of an index (POSIX.1-2024 if_indextoname, docs/libc.md
   § Sockets). The core has no interface: a null pointer with errno ENXIO, ifname left as it was. */
#include <errno.h>
#include <net/if.h>
#include <stddef.h>

char *if_indextoname(unsigned ifindex, char *ifname)
{
    (void)ifindex;
    (void)ifname;
    errno = ENXIO;
    return NULL;
}
