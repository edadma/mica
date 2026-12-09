// The types and constants: arpa/inet.h alone makes AF_INET and AF_INET6 visible, through netinet/in.h
// and sys/socket.h; socklen_t has 32 bits; the structures have the members and sizes POSIX gives them;
// INADDR_ANY and INADDR_BROADCAST, the protocol numbers, the text lengths, and in6addr_any and
// in6addr_loopback with the initializers they are made from (POSIX.1-2024 netinet/in.h, sys/socket.h).
#include "test.h"
#include "posix_prelude.h"
#include <arpa/inet.h>
int main(void) {
    struct sockaddr_in s;
    struct in6_addr any = IN6ADDR_ANY_INIT, lo = IN6ADDR_LOOPBACK_INIT;
    s.sin_family = AF_INET; s.sin_port = htons(80); s.sin_addr.s_addr = INADDR_BROADCAST;
    pd(AF_UNSPEC); pd(AF_INET); pd(AF_INET6); pd(AF_UNIX); pd(sizeof(socklen_t)); pd(sizeof(sa_family_t)); pd(sizeof(struct sockaddr)); nl();
    pd(sizeof(struct sockaddr_in)); pd(sizeof(struct sockaddr_in6)); pd(sizeof(struct sockaddr_storage) >= sizeof(struct sockaddr_in6));
    pd(sizeof(struct in6_addr)); pd(sizeof(in_port_t)); pd(sizeof(in_addr_t)); pd(INET_ADDRSTRLEN); pd(INET6_ADDRSTRLEN); nl();
    pd(INADDR_ANY == 0); pd(INADDR_BROADCAST == 0xFFFFFFFFul); pd(s.sin_addr.s_addr == 0xFFFFFFFFul); pd(s.sin_port == 0x5000);
    pd(IPPROTO_IP); pd(IPPROTO_ICMP); pd(IPPROTO_TCP); pd(IPPROTO_UDP); pd(IPPROTO_IPV6); pd(IPPROTO_RAW); nl();
    pd(!memcmp(&any, &in6addr_any, 16)); pd(!memcmp(&lo, &in6addr_loopback, 16)); pd(in6addr_loopback.s6_addr[15]); pd(lo.s6_addr[14]); nl();
    return 0;
}
