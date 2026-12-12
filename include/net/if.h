/* POSIX.1-2024's net/if.h (docs/libc.md § Sockets): the network interfaces' names and indexes. The
   core has no interface: if_nameindex's array holds its ending entry alone, no name has an index and
   no index a name. */
#ifndef _NET_IF_H
#define _NET_IF_H

/* One interface; the array if_nameindex returns ends with an index of 0 and a null name. */
struct if_nameindex {
    unsigned if_index;
    char *if_name;
};

/* The longest interface name, its NUL counted. */
#define IF_NAMESIZE 16

void if_freenameindex(struct if_nameindex *ptr);
char *if_indextoname(unsigned ifindex, char *ifname);
struct if_nameindex *if_nameindex(void);
unsigned if_nametoindex(const char *ifname);

#endif
