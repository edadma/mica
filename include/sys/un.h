/* POSIX.1-2024's sys/un.h: the address of a UNIX domain socket, AF_UNIX's (sys/socket.h). No socket
   can be made here; the structure is what a program fills and passes. sun_path holds 108 bytes, as
   Linux's does. */
#ifndef _SYS_UN_H
#define _SYS_UN_H

#ifndef __YALIBC_SA_FAMILY_T
#define __YALIBC_SA_FAMILY_T
typedef unsigned short sa_family_t;
#endif

struct sockaddr_un {
    sa_family_t sun_family;
    char sun_path[108];
};

#endif
