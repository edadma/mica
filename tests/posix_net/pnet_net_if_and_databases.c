// net/if.h, netdb.h's databases and netinet/in.h's IPV6_ options, with no network (POSIX.1-2024,
// docs/libc.md § Sockets). No interface: if_nameindex's array is its ending entry alone (index 0, null
// name) and is freed, if_nametoindex answers 0 leaving errno, if_indextoname a null pointer with ENXIO
// and its buffer untouched. Each database is empty: every get function a null pointer, before and
// after its set and end functions, errno left as it was (7). Then the macros' values and each
// structure's members by name.
#include <net/if.h>
#include <netdb.h>
#include <netinet/in.h>
#include <errno.h>
#include <stdio.h>
#define V(n) printf("%s %ld\n", #n, (long)(n))
#define N(call) errno = 7; printf("%s %d %d\n", #call, (call) == NULL, errno)
int main(void) {
    struct if_nameindex *list;
    char name[IF_NAMESIZE] = "unchanged";
    struct hostent h; struct netent n; struct protoent p; struct servent s; struct ipv6_mreq mr;
    unsigned u;

    errno = 0; list = if_nameindex();
    printf("%d %u %d %d\n", list != NULL, list->if_index, list->if_name == NULL, errno);
    if_freenameindex(list);
    errno = 7; u = if_nametoindex("lo"); printf("%u %d\n", u, errno);
    errno = 7; u = if_nametoindex(""); printf("%u %d\n", u, errno);
    errno = 0; u = if_indextoname(1, name) == NULL; printf("%u %d %s\n", u, errno == ENXIO, name);
    errno = 0; u = if_indextoname(0, name) == NULL; printf("%u %d %s\n", u, errno == ENXIO, name);
    V(IF_NAMESIZE);

    N(gethostent()); sethostent(1); N(gethostent()); endhostent(); N(gethostent()); sethostent(0);
    N(getnetent()); N(getnetbyaddr(127, AF_INET)); N(getnetbyname("loopback"));
    setnetent(1); N(getnetent()); endnetent(); N(getnetbyname("loopback"));
    N(getprotoent()); N(getprotobyname("tcp")); N(getprotobynumber(IPPROTO_TCP));
    setprotoent(1); N(getprotoent()); endprotoent(); N(getprotobynumber(IPPROTO_UDP));
    N(getservent()); N(getservbyname("http", "tcp")); N(getservbyname("http", NULL));
    N(getservbyport(htons(80), "tcp")); N(getservbyport(htons(80), NULL));
    setservent(1); N(getservent()); endservent(); N(getservbyname("domain", "udp"));

    V(IPPORT_RESERVED);
    V(AI_PASSIVE); V(AI_CANONNAME); V(AI_NUMERICHOST); V(AI_NUMERICSERV); V(AI_V4MAPPED); V(AI_ALL);
    V(AI_ADDRCONFIG);
    V(NI_NOFQDN); V(NI_NUMERICHOST); V(NI_NAMEREQD); V(NI_NUMERICSERV); V(NI_NUMERICSCOPE); V(NI_DGRAM);
    V(EAI_AGAIN); V(EAI_BADFLAGS); V(EAI_FAIL); V(EAI_FAMILY); V(EAI_MEMORY); V(EAI_NONAME);
    V(EAI_OVERFLOW); V(EAI_SERVICE); V(EAI_SOCKTYPE); V(EAI_SYSTEM);
    V(IPV6_JOIN_GROUP); V(IPV6_LEAVE_GROUP); V(IPV6_MULTICAST_HOPS); V(IPV6_MULTICAST_IF);
    V(IPV6_MULTICAST_LOOP); V(IPV6_UNICAST_HOPS); V(IPV6_V6ONLY);

    h.h_name = name; h.h_aliases = NULL; h.h_addrtype = AF_INET; h.h_length = 4; h.h_addr_list = NULL;
    n.n_name = name; n.n_aliases = NULL; n.n_addrtype = AF_INET; n.n_net = 0x7F000000ul;
    p.p_name = name; p.p_aliases = NULL; p.p_proto = IPPROTO_TCP;
    s.s_name = name; s.s_aliases = NULL; s.s_port = 80; s.s_proto = name;
    mr.ipv6mr_multiaddr = in6addr_any; mr.ipv6mr_interface = 3;
    printf("%d %d %lu %d %d %u\n", h.h_addrtype + h.h_length, n.n_addrtype, (unsigned long)n.n_net,
           p.p_proto, s.s_port, mr.ipv6mr_interface);
    return 0;
}
