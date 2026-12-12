/* getaddrinfo: the addresses of a host name and service (POSIX.1-2024 getaddrinfo, docs/libc.md
   § Sockets). The core has no name service and no hosts or services database, so it translates the
   numeric forms alone:

   - nodename: an AF_INET address in inet_addr's dot notation (the page: "address strings using
     Internet standard dot notation as specified in inet_addr() are valid"), or an AF_INET6 one as
     inet_pton reads it, which may end in '%' and
     a decimal scope identifier of at most 2147483647 (sin6_scope_id). A null nodename is the loopback address, or with
     AI_PASSIVE the wildcard address, of each family asked for, AF_INET first. Any other name does not
     resolve: EAI_NONAME, with AI_NUMERICHOST or without.
   - servname: a decimal port of at most 65535, or null for port 0. Any other is EAI_NONAME under
     AI_NUMERICSERV and EAI_SERVICE without, no service being known; so is any servname at all for a
     raw socket.
   - hints: ai_family AF_UNSPEC, AF_INET or AF_INET6 (else EAI_FAMILY); ai_socktype 0 or one of the
     four socket types (else EAI_SOCKTYPE); ai_flags of the AI_ flags alone (else EAI_BADFLAGS). An
     address of a family not asked for is EAI_NONAME, except that an AF_INET address asked for as
     AF_INET6 with AI_V4MAPPED is answered IPv4-mapped. AI_ADDRCONFIG answers EAI_NONAME: no address
     of either family is configured on a system with no interface.

   Each address is answered once for each socket type the hints leave: SOCK_STREAM with IPPROTO_TCP
   and SOCK_DGRAM with IPPROTO_UDP, each where ai_protocol is 0 or its own (a stream or datagram type
   asked for with the other's protocol is EAI_SOCKTYPE); SOCK_RAW or SOCK_SEQPACKET with the protocol
   given; and a protocol that is neither's with no type given, SOCK_RAW. With AI_CANONNAME and a
   nodename, the first structure's ai_canonname is a copy of nodename. Every structure's ai_flags is
   0. EAI_MEMORY where malloc fails, with nothing left allocated. */
#include <arpa/inet.h>
#include <netdb.h>
#include <stdlib.h>
#include <string.h>

/* One answer: the structure and the address it points to. */
struct entry {
    struct addrinfo ai;
    union {
        struct sockaddr_in in;
        struct sockaddr_in6 in6;
    } sa;
};

#define FLAGS \
    (AI_PASSIVE | AI_CANONNAME | AI_NUMERICHOST | AI_NUMERICSERV | AI_V4MAPPED | AI_ALL | AI_ADDRCONFIG)

/* The decimal number that is the whole of s, where it is one of at most max; else -1. */
static long number(const char *s, unsigned long max)
{
    unsigned long n = 0;

    if (*s == '\0')
        return -1;
    for (; *s != '\0'; s++) {
        if (*s < '0' || *s > '9' || n > (max - (unsigned long)(*s - '0')) / 10)
            return -1;
        n = n * 10 + (unsigned long)(*s - '0');
    }
    return (long)n;
}

/* Read s as an AF_INET address in the dot notation inet_addr's page gives: one to four numbers
   between dots, each decimal, octal after a leading 0 or hexadecimal after 0x; the last fills the
   bytes the others leave (a.b.c.d, a.b.c with c of 16 bits, a.b with b of 24, a of 32) and each
   other is one byte. 1 with the address at out, or 0 where s is not one. */
static int dotted(const char *s, struct in_addr *out)
{
    unsigned long part[4], address = 0;
    int count = 0, i;

    for (;;) {
        unsigned long n = 0;
        unsigned base = 10, d;
        int digits = 0;

        if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
            base = 16;
            s += 2;
        } else if (s[0] == '0')
            base = 8;
        for (;; s++, digits++) {
            if (*s >= '0' && *s <= '9')
                d = (unsigned)(*s - '0');
            else if (*s >= 'a' && *s <= 'f')
                d = (unsigned)(*s - 'a') + 10;
            else if (*s >= 'A' && *s <= 'F')
                d = (unsigned)(*s - 'A') + 10;
            else
                break;
            if (d >= base || n > (0xFFFFFFFFul - d) / base)
                return 0;
            n = n * base + d;
        }
        if (digits == 0)
            return 0;
        part[count++] = n;
        if (*s == '\0')
            break;
        if (*s != '.' || count == 4)
            return 0;
        s++;
    }
    for (i = 0; i < count - 1; i++) {
        if (part[i] > 0xFF)
            return 0;
        address |= part[i] << (24 - 8 * i);
    }
    if (part[i] > 0xFFFFFFFFul >> (8 * i))
        return 0;
    out->s_addr = htonl(address | part[i]);
    return 1;
}

int getaddrinfo(const char *restrict nodename, const char *restrict servname,
                const struct addrinfo *restrict hints, struct addrinfo **restrict res)
{
    int flags = 0, family = AF_UNSPEC, socktype = 0, protocol = 0;
    int types[2], protocols[2], kinds = 0;
    int want4, want6, f, i;
    long port = 0;
    unsigned long scope = 0;
    struct in_addr a4;
    struct in6_addr a6;
    struct addrinfo *head = NULL, **tail = &head;

    if (nodename == NULL && servname == NULL)
        return EAI_NONAME;
    if (hints != NULL) {
        flags = hints->ai_flags;
        family = hints->ai_family;
        socktype = hints->ai_socktype;
        protocol = hints->ai_protocol;
    }
    if (flags & ~FLAGS)
        return EAI_BADFLAGS;
    if (family != AF_UNSPEC && family != AF_INET && family != AF_INET6)
        return EAI_FAMILY;
    if (socktype != 0 && socktype != SOCK_STREAM && socktype != SOCK_DGRAM && socktype != SOCK_RAW
        && socktype != SOCK_SEQPACKET)
        return EAI_SOCKTYPE;

    if ((socktype == 0 || socktype == SOCK_STREAM) && (protocol == 0 || protocol == IPPROTO_TCP)) {
        types[kinds] = SOCK_STREAM;
        protocols[kinds++] = IPPROTO_TCP;
    }
    if ((socktype == 0 || socktype == SOCK_DGRAM) && (protocol == 0 || protocol == IPPROTO_UDP)) {
        types[kinds] = SOCK_DGRAM;
        protocols[kinds++] = IPPROTO_UDP;
    }
    if (kinds == 0) {
        if (socktype == SOCK_STREAM || socktype == SOCK_DGRAM)
            return EAI_SOCKTYPE;
        types[0] = socktype != 0 ? socktype : SOCK_RAW;
        protocols[0] = protocol;
        kinds = 1;
    }

    if (servname != NULL) {
        port = number(servname, 65535);
        if (port < 0)
            return flags & AI_NUMERICSERV ? EAI_NONAME : EAI_SERVICE;
        if (types[0] == SOCK_RAW)
            return EAI_SERVICE;
    }

    want4 = family != AF_INET6;
    want6 = family != AF_INET;
    if (nodename == NULL) {
        a4.s_addr = flags & AI_PASSIVE ? INADDR_ANY : htonl(0x7F000001ul);
        a6 = flags & AI_PASSIVE ? in6addr_any : in6addr_loopback;
    } else if (dotted(nodename, &a4)) {
        if (family == AF_INET6) {
            if (!(flags & AI_V4MAPPED))
                return EAI_NONAME;
            memset(&a6, 0, sizeof a6);
            a6.s6_addr[10] = a6.s6_addr[11] = 0xFF;
            memcpy(a6.s6_addr + 12, &a4, 4);
        } else
            want6 = 0;
    } else {
        char text[INET6_ADDRSTRLEN];
        const char *zone = strchr(nodename, '%');
        size_t n = zone != NULL ? (size_t)(zone - nodename) : strlen(nodename);
        long id = zone != NULL ? number(zone + 1, 0x7FFFFFFFul) : 0;

        if (n >= sizeof text || id < 0)
            return EAI_NONAME;
        memcpy(text, nodename, n);
        text[n] = '\0';
        if (inet_pton(AF_INET6, text, &a6) != 1 || family == AF_INET)
            return EAI_NONAME;
        scope = (unsigned long)id;
        want4 = 0;
    }
    if (flags & AI_ADDRCONFIG)
        return EAI_NONAME;

    for (f = 0; f < 2; f++) {
        if (!(f == 0 ? want4 : want6))
            continue;
        for (i = 0; i < kinds; i++) {
            struct entry *e = calloc(1, sizeof *e);

            if (e == NULL) {
                freeaddrinfo(head);
                return EAI_MEMORY;
            }
            *tail = &e->ai;
            tail = &e->ai.ai_next;
            e->ai.ai_socktype = types[i];
            e->ai.ai_protocol = protocols[i];
            e->ai.ai_addr = (struct sockaddr *)&e->sa;
            if (f == 0) {
                e->ai.ai_family = AF_INET;
                e->ai.ai_addrlen = sizeof e->sa.in;
                e->sa.in.sin_family = AF_INET;
                e->sa.in.sin_port = htons((uint16_t)port);
                e->sa.in.sin_addr = a4;
            } else {
                e->ai.ai_family = AF_INET6;
                e->ai.ai_addrlen = sizeof e->sa.in6;
                e->sa.in6.sin6_family = AF_INET6;
                e->sa.in6.sin6_port = htons((uint16_t)port);
                e->sa.in6.sin6_addr = a6;
                e->sa.in6.sin6_scope_id = scope;
            }
        }
    }
    if ((flags & AI_CANONNAME) && nodename != NULL) {
        size_t n = strlen(nodename) + 1;

        head->ai_canonname = malloc(n);
        if (head->ai_canonname == NULL) {
            freeaddrinfo(head);
            return EAI_MEMORY;
        }
        memcpy(head->ai_canonname, nodename, n);
    }
    *res = head;
    return 0;
}
