/* What POSIX.1-2024's netinet/in.h defines that needs no system (docs/libc.md § Internet addresses):
   the Internet address types and structures, the address constants and tests, the protocol numbers
   (IANA's), and the byte-order functions of arpa/inet.h. sys/socket.h comes with it, for its address
   families and the socket functions the IPV6_ options (Linux's numbers) are passed to. */
#ifndef _NETINET_IN_H
#define _NETINET_IN_H

#include <stdint.h>
#include <sys/socket.h>

typedef uint16_t in_port_t;
typedef uint32_t in_addr_t;

/* An AF_INET address, in network byte order. */
struct in_addr {
    in_addr_t s_addr;
};

struct sockaddr_in {
    sa_family_t sin_family;
    in_port_t sin_port;
    struct in_addr sin_addr;
};

/* An AF_INET6 address, its 16 bytes in network byte order. */
struct in6_addr {
    uint8_t s6_addr[16];
};

struct sockaddr_in6 {
    sa_family_t sin6_family;
    in_port_t sin6_port;
    uint32_t sin6_flowinfo;
    struct in6_addr sin6_addr;
    uint32_t sin6_scope_id;
};

struct ipv6_mreq {
    struct in6_addr ipv6mr_multiaddr;
    unsigned ipv6mr_interface;
};

#define IPPROTO_IP 0
#define IPPROTO_ICMP 1
#define IPPROTO_TCP 6
#define IPPROTO_UDP 17
#define IPPROTO_IPV6 41
#define IPPROTO_RAW 255

/* The socket options of level IPPROTO_IPV6. */
#define IPV6_UNICAST_HOPS 16
#define IPV6_MULTICAST_IF 17
#define IPV6_MULTICAST_HOPS 18
#define IPV6_MULTICAST_LOOP 19
#define IPV6_JOIN_GROUP 20
#define IPV6_LEAVE_GROUP 21
#define IPV6_V6ONLY 26

#define INADDR_ANY ((in_addr_t)0x00000000ul)
#define INADDR_BROADCAST ((in_addr_t)0xFFFFFFFFul)

/* The longest text inet_ntop writes for each family, its NUL counted. */
#define INET_ADDRSTRLEN 16
#define INET6_ADDRSTRLEN 46

/* The AF_INET6 unspecified address, ::, and the loopback address, ::1. */
#define IN6ADDR_ANY_INIT { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }
#define IN6ADDR_LOOPBACK_INIT { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 } }
extern const struct in6_addr in6addr_any;
extern const struct in6_addr in6addr_loopback;

/* Whether the AF_INET6 address at a is of the kind `what` names, one of the __YALIBC_IN6_ numbers;
   answers 1 or 0. The IN6_IS_ADDR_ tests are calls of it, each reading its argument once. */
int __yalibc_in6_is(const struct in6_addr *a, int what);

#define __YALIBC_IN6_UNSPECIFIED 0
#define __YALIBC_IN6_LOOPBACK 1
#define __YALIBC_IN6_MULTICAST 2
#define __YALIBC_IN6_LINKLOCAL 3
#define __YALIBC_IN6_SITELOCAL 4
#define __YALIBC_IN6_V4MAPPED 5
#define __YALIBC_IN6_V4COMPAT 6
#define __YALIBC_IN6_MC_NODELOCAL 7
#define __YALIBC_IN6_MC_LINKLOCAL 8
#define __YALIBC_IN6_MC_SITELOCAL 9
#define __YALIBC_IN6_MC_ORGLOCAL 10
#define __YALIBC_IN6_MC_GLOBAL 11

#define IN6_IS_ADDR_UNSPECIFIED(a) __yalibc_in6_is(a, __YALIBC_IN6_UNSPECIFIED)
#define IN6_IS_ADDR_LOOPBACK(a) __yalibc_in6_is(a, __YALIBC_IN6_LOOPBACK)
#define IN6_IS_ADDR_MULTICAST(a) __yalibc_in6_is(a, __YALIBC_IN6_MULTICAST)
#define IN6_IS_ADDR_LINKLOCAL(a) __yalibc_in6_is(a, __YALIBC_IN6_LINKLOCAL)
#define IN6_IS_ADDR_SITELOCAL(a) __yalibc_in6_is(a, __YALIBC_IN6_SITELOCAL)
#define IN6_IS_ADDR_V4MAPPED(a) __yalibc_in6_is(a, __YALIBC_IN6_V4MAPPED)
#define IN6_IS_ADDR_V4COMPAT(a) __yalibc_in6_is(a, __YALIBC_IN6_V4COMPAT)
#define IN6_IS_ADDR_MC_NODELOCAL(a) __yalibc_in6_is(a, __YALIBC_IN6_MC_NODELOCAL)
#define IN6_IS_ADDR_MC_LINKLOCAL(a) __yalibc_in6_is(a, __YALIBC_IN6_MC_LINKLOCAL)
#define IN6_IS_ADDR_MC_SITELOCAL(a) __yalibc_in6_is(a, __YALIBC_IN6_MC_SITELOCAL)
#define IN6_IS_ADDR_MC_ORGLOCAL(a) __yalibc_in6_is(a, __YALIBC_IN6_MC_ORGLOCAL)
#define IN6_IS_ADDR_MC_GLOBAL(a) __yalibc_in6_is(a, __YALIBC_IN6_MC_GLOBAL)

/* Host to network byte order and back: the network's is most significant first, Bitty8's least. */
uint32_t htonl(uint32_t hostlong);
uint16_t htons(uint16_t hostshort);
uint32_t ntohl(uint32_t netlong);
uint16_t ntohs(uint16_t netshort);

#endif
