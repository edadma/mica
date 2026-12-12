/* if_nametoindex: the index of the interface of a name (POSIX.1-2024 if_nametoindex, docs/libc.md
   § Sockets). The core has no interface: 0, the answer for a name that is none's. */
#include <net/if.h>

unsigned if_nametoindex(const char *ifname)
{
    (void)ifname;
    return 0;
}
