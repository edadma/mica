/* getnameinfo: the host name and service of a socket address (POSIX.1-2024 getnameinfo, docs/libc.md
   § Sockets). The core has no name service and no services database, so it answers the numeric forms
   alone, whatever NI_NUMERICHOST, NI_NUMERICSERV, NI_NUMERICSCOPE, NI_NOFQDN and NI_DGRAM say:

   - node: the address as inet_ntop writes it; an AF_INET6 address with a scope identifier that is
     not 0 is followed by '%' and the identifier in decimal. With NI_NAMEREQD it is EAI_NONAME, no
     host's name being found.
   - service: the port in decimal.

   Each is written only where its buffer is not null and its length not 0; where neither is asked
   for, EAI_NONAME. A text that does not fit its buffer with its NUL is EAI_OVERFLOW (a node already
   written stays). A family other than AF_INET and AF_INET6, or a salen shorter than the family's
   structure, is EAI_FAMILY; a flag that is no NI_ flag, EAI_BADFLAGS. */
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>

#define FLAGS (NI_NOFQDN | NI_NUMERICHOST | NI_NAMEREQD | NI_NUMERICSERV | NI_NUMERICSCOPE | NI_DGRAM)

/* Write n in decimal at s, with its NUL: at most 11 bytes. */
static void decimal(char *s, unsigned long n)
{
    char digits[10];
    int count = 0;

    do {
        digits[count++] = (char)('0' + n % 10);
        n /= 10;
    } while (n != 0);
    while (count > 0)
        *s++ = digits[--count];
    *s = '\0';
}

int getnameinfo(const struct sockaddr *restrict sa, socklen_t salen, char *restrict node,
                socklen_t nodelen, char *restrict service, socklen_t servicelen, int flags)
{
    struct sockaddr_in a4;
    struct sockaddr_in6 a6;
    sa_family_t family;
    in_port_t port;
    char text[INET6_ADDRSTRLEN + 11];

    if (flags & ~FLAGS)
        return EAI_BADFLAGS;
    if (salen < sizeof family)
        return EAI_FAMILY;
    memcpy(&family, sa, sizeof family);
    if (family == AF_INET && salen >= sizeof a4) {
        memcpy(&a4, sa, sizeof a4);
        port = a4.sin_port;
    } else if (family == AF_INET6 && salen >= sizeof a6) {
        memcpy(&a6, sa, sizeof a6);
        port = a6.sin6_port;
    } else
        return EAI_FAMILY;
    if (node == NULL)
        nodelen = 0;
    if (service == NULL)
        servicelen = 0;
    if (nodelen == 0 && servicelen == 0)
        return EAI_NONAME;

    if (nodelen != 0) {
        if (flags & NI_NAMEREQD)
            return EAI_NONAME;
        if (family == AF_INET)
            inet_ntop(AF_INET, &a4.sin_addr, text, sizeof text);
        else {
            inet_ntop(AF_INET6, &a6.sin6_addr, text, sizeof text);
            if (a6.sin6_scope_id != 0) {
                size_t n = strlen(text);

                text[n] = '%';
                decimal(text + n + 1, a6.sin6_scope_id);
            }
        }
        if (strlen(text) >= nodelen)
            return EAI_OVERFLOW;
        strcpy(node, text);
    }
    if (servicelen != 0) {
        decimal(text, ntohs(port));
        if (strlen(text) >= servicelen)
            return EAI_OVERFLOW;
        strcpy(service, text);
    }
    return 0;
}
