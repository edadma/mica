/* POSIX.1-2024's sys/socket.h (docs/libc.md § Internet addresses, § Sockets): the address families and
   the types that carry an address, the socket types, options and message flags, the ancillary-data
   macros, and the socket functions. The core has no network: its socket and socketpair support no
   address family and its other functions find no socket (README § Porting names the family a port
   replaces together). The AF_, SOL_, SO_, SCM_, SHUT_ and MSG_ numbers are Linux's, as errno.h's past
   Version 7's are; SOCK_NONBLOCK, SOCK_CLOEXEC, SOCK_CLOFORK, MSG_CMSG_CLOEXEC and MSG_CMSG_CLOFORK
   are this library's own, Linux's not fitting an int of 16 bits. */
#ifndef _SYS_SOCKET_H
#define _SYS_SOCKET_H

#include <stdint.h>
#include <sys/types.h>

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

/* One piece of a message's data; sys/uio.h's too, under the same guard. */
#ifndef __YALIBC_IOVEC
#define __YALIBC_IOVEC
struct iovec {
    void *iov_base;
    size_t iov_len;
};
#endif

/* A message for sendmsg and recvmsg: where its address, its data and its ancillary data are. */
struct msghdr {
    void *msg_name;
    socklen_t msg_namelen;
    struct iovec *msg_iov;
    int msg_iovlen;
    void *msg_control;
    socklen_t msg_controllen;
    int msg_flags;
};

/* The header of one ancillary data object; its data follows it. cmsg_len counts both. */
struct cmsghdr {
    socklen_t cmsg_len;
    int cmsg_level;
    int cmsg_type;
};

/* SO_LINGER's value. */
struct linger {
    int l_onoff;
    int l_linger;
};

#define SCM_RIGHTS 1

/* n rounded up to the alignment an ancillary data object starts at, size_t's size. */
#define __YALIBC_CMSG_ALIGN(n) (((size_t)(n) + sizeof(size_t) - 1) & ~(sizeof(size_t) - 1))

#define CMSG_DATA(cmsg) ((unsigned char *)(cmsg) + __YALIBC_CMSG_ALIGN(sizeof(struct cmsghdr)))
#define CMSG_LEN(length) ((socklen_t)(__YALIBC_CMSG_ALIGN(sizeof(struct cmsghdr)) + (length)))
#define CMSG_SPACE(length) \
    ((socklen_t)(__YALIBC_CMSG_ALIGN(sizeof(struct cmsghdr)) + __YALIBC_CMSG_ALIGN(length)))
#define CMSG_FIRSTHDR(mhdr) \
    ((mhdr)->msg_controllen >= sizeof(struct cmsghdr) ? (struct cmsghdr *)(mhdr)->msg_control \
                                                      : (struct cmsghdr *)0)
/* The object after cmsg, or a null pointer where no whole header is left after it (or cmsg's own
   length is less than a header's, which would never advance); the first object for a null cmsg. */
#define CMSG_NXTHDR(mhdr, cmsg) __yalibc_cmsg_nxthdr(mhdr, cmsg)
struct cmsghdr *__yalibc_cmsg_nxthdr(const struct msghdr *mhdr, const struct cmsghdr *cmsg);

#define SOCK_STREAM 1
#define SOCK_DGRAM 2
#define SOCK_RAW 3
#define SOCK_SEQPACKET 5

/* Flags or'ed into a socket type. */
#define SOCK_NONBLOCK 0x0800
#define SOCK_CLOEXEC 0x1000
#define SOCK_CLOFORK 0x2000

#define SOL_SOCKET 1

#define SO_DEBUG 1
#define SO_REUSEADDR 2
#define SO_TYPE 3
#define SO_ERROR 4
#define SO_DONTROUTE 5
#define SO_BROADCAST 6
#define SO_SNDBUF 7
#define SO_RCVBUF 8
#define SO_KEEPALIVE 9
#define SO_OOBINLINE 10
#define SO_LINGER 13
#define SO_RCVLOWAT 18
#define SO_SNDLOWAT 19
#define SO_RCVTIMEO 20
#define SO_SNDTIMEO 21
#define SO_ACCEPTCONN 30
#define SO_PROTOCOL 38
#define SO_DOMAIN 39

#define SOMAXCONN 128

#define MSG_OOB 0x0001
#define MSG_PEEK 0x0002
#define MSG_DONTROUTE 0x0004
#define MSG_CTRUNC 0x0008
#define MSG_TRUNC 0x0020
#define MSG_EOR 0x0080
#define MSG_WAITALL 0x0100
#define MSG_CMSG_CLOEXEC 0x1000
#define MSG_CMSG_CLOFORK 0x2000
#define MSG_NOSIGNAL 0x4000

#define SHUT_RD 0
#define SHUT_WR 1
#define SHUT_RDWR 2

/* What each function taking a socket answers in the core, where no descriptor is one: -1, with errno
   EBADF for a descriptor that is not open and ENOTSOCK for one that is. */
int __yalibc_notsock(int fd);

int accept(int socket, struct sockaddr *restrict address, socklen_t *restrict address_len);
int accept4(int socket, struct sockaddr *restrict address, socklen_t *restrict address_len, int flag);
int bind(int socket, const struct sockaddr *address, socklen_t address_len);
int connect(int socket, const struct sockaddr *address, socklen_t address_len);
int getpeername(int socket, struct sockaddr *restrict address, socklen_t *restrict address_len);
int getsockname(int socket, struct sockaddr *restrict address, socklen_t *restrict address_len);
int getsockopt(int socket, int level, int option_name, void *restrict option_value,
               socklen_t *restrict option_len);
int listen(int socket, int backlog);
ssize_t recv(int socket, void *buffer, size_t length, int flags);
ssize_t recvfrom(int socket, void *restrict buffer, size_t length, int flags,
                 struct sockaddr *restrict address, socklen_t *restrict address_len);
ssize_t recvmsg(int socket, struct msghdr *message, int flags);
ssize_t send(int socket, const void *buffer, size_t length, int flags);
ssize_t sendmsg(int socket, const struct msghdr *message, int flags);
ssize_t sendto(int socket, const void *message, size_t length, int flags,
               const struct sockaddr *dest_addr, socklen_t dest_len);
int setsockopt(int socket, int level, int option_name, const void *option_value, socklen_t option_len);
int shutdown(int socket, int how);
int sockatmark(int s);
int socket(int domain, int type, int protocol);
int socketpair(int domain, int type, int protocol, int socket_vector[2]);

#endif
