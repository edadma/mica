/* POSIX.1-2024's netdb.h (docs/libc.md § Sockets): the network databases and the translation between
   names and addresses. The core has no name service and its host, network, protocol and service
   databases are empty: getaddrinfo and getnameinfo translate the numeric forms alone, and each
   database's functions find no entry. The AI_, NI_ and EAI_ numbers are Linux's (NI_NUMERICSCOPE,
   which Linux lacks, is this library's own). */
#ifndef _NETDB_H
#define _NETDB_H

#include <stdint.h>
#include <netinet/in.h>

struct hostent {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};

struct netent {
    char *n_name;
    char **n_aliases;
    int n_addrtype;
    uint32_t n_net;
};

struct protoent {
    char *p_name;
    char **p_aliases;
    int p_proto;
};

struct servent {
    char *s_name;
    char **s_aliases;
    int s_port;
    char *s_proto;
};

/* The first port number that is not reserved. */
#define IPPORT_RESERVED 1024

/* One address getaddrinfo answers; freeaddrinfo frees the list. */
struct addrinfo {
    int ai_flags;
    int ai_family;
    int ai_socktype;
    int ai_protocol;
    socklen_t ai_addrlen;
    struct sockaddr *ai_addr;
    char *ai_canonname;
    struct addrinfo *ai_next;
};

/* addrinfo's ai_flags. */
#define AI_PASSIVE 0x0001
#define AI_CANONNAME 0x0002
#define AI_NUMERICHOST 0x0004
#define AI_V4MAPPED 0x0008
#define AI_ALL 0x0010
#define AI_ADDRCONFIG 0x0020
#define AI_NUMERICSERV 0x0400

/* getnameinfo's flags. */
#define NI_NUMERICHOST 0x0001
#define NI_NUMERICSERV 0x0002
#define NI_NOFQDN 0x0004
#define NI_NAMEREQD 0x0008
#define NI_DGRAM 0x0010
#define NI_NUMERICSCOPE 0x0100

/* What getaddrinfo and getnameinfo return on failure; gai_strerror has each one's message. */
#define EAI_BADFLAGS (-1)
#define EAI_NONAME (-2)
#define EAI_AGAIN (-3)
#define EAI_FAIL (-4)
#define EAI_FAMILY (-6)
#define EAI_SOCKTYPE (-7)
#define EAI_SERVICE (-8)
#define EAI_MEMORY (-10)
#define EAI_SYSTEM (-11)
#define EAI_OVERFLOW (-12)

void endhostent(void);
void endnetent(void);
void endprotoent(void);
void endservent(void);
void freeaddrinfo(struct addrinfo *ai);
const char *gai_strerror(int ecode);
int getaddrinfo(const char *restrict nodename, const char *restrict servname,
                const struct addrinfo *restrict hints, struct addrinfo **restrict res);
struct hostent *gethostent(void);
int getnameinfo(const struct sockaddr *restrict sa, socklen_t salen, char *restrict node,
                socklen_t nodelen, char *restrict service, socklen_t servicelen, int flags);
struct netent *getnetbyaddr(uint32_t net, int type);
struct netent *getnetbyname(const char *name);
struct netent *getnetent(void);
struct protoent *getprotobyname(const char *name);
struct protoent *getprotobynumber(int proto);
struct protoent *getprotoent(void);
struct servent *getservbyname(const char *name, const char *proto);
struct servent *getservbyport(int port, const char *proto);
struct servent *getservent(void);
void sethostent(int stayopen);
void setnetent(int stayopen);
void setprotoent(int stayopen);
void setservent(int stayopen);

#endif
