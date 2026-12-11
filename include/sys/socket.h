/* What POSIX.1-2024's sys/socket.h defines that needs no system (docs/libc.md § Internet addresses):
   the address families and the types that carry an address. The socket functions themselves need a
   system and are not provided. The AF_ numbers are Linux's, as errno.h's past Version 7's are. */
#ifndef _SYS_SOCKET_H
#define _SYS_SOCKET_H

#include <stdint.h>

/* An address family; sys/un.h's too, under the same guard. */
#ifndef __YALIBC_SA_FAMILY_T
#define __YALIBC_SA_FAMILY_T
typedef unsigned short sa_family_t;
#endif

/* The length of a socket address: an unsigned type of at least 32 bits. */
#ifndef __YALIBC_SOCKLEN_T
#define __YALIBC_SOCKLEN_T
typedef uint32_t socklen_t;
#endif

/* A socket address: its family and then its bytes. */
struct sockaddr {
    sa_family_t sa_family;
    char sa_data[14];
};

/* Room for a socket address of any family provided (sockaddr_in6's 28 bytes). */
struct sockaddr_storage {
    sa_family_t ss_family;
    char __ss_data[26];
};

#define AF_UNSPEC 0
#define AF_UNIX 1
#define AF_INET 2
#define AF_INET6 10

#endif
