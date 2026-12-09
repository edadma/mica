/* POSIX.1-2024's arpa/inet.h (docs/libc.md § Internet addresses): the byte-order functions and the
   conversions between Internet addresses and text. It includes netinet/in.h, which POSIX allows, for
   in_port_t, in_addr_t, struct in_addr, INET_ADDRSTRLEN, INET6_ADDRSTRLEN, the byte-order functions,
   and through it sys/socket.h's socklen_t and AF_ families. inet_addr and inet_ntoa, obsolescent, are
   not provided. */
#ifndef _ARPA_INET_H
#define _ARPA_INET_H

#include <netinet/in.h>

const char *inet_ntop(int af, const void *restrict src, char *restrict dst, socklen_t size);
int inet_pton(int af, const char *restrict src, void *restrict dst);

#endif
