// getaddrinfo's edges (POSIX.1-2024 getaddrinfo, docs/libc.md § Sockets). Ports: 0, 65535 and
// leading zeros are read; 65536, a number past any word, an empty string, a sign, a space and a
// trailing letter are no port. Scope identifiers: decimal after '%', up to 2147483647; an empty one,
// a name, one too large, and one on an AF_INET address do not resolve. An empty nodename and one
// longer than any address do not resolve. An AF_INET address is read in inet_addr's dot notation: one
// to four parts, the last filling the bytes left, each decimal, octal or hexadecimal; a part too
// large, a fifth part, an empty one, "0x" alone, an 8 in octal and a space are no address. Types and protocols: a protocol picks its type; a type with
// the other's protocol is EAI_SOCKTYPE; a protocol that is neither's is a raw socket's, and a raw
// socket has no service (EAI_SERVICE); SOCK_SEQPACKET keeps the protocol given. AI_V4MAPPED is
// ignored unless the family is AF_INET6, leaves an AF_INET6 address alone, and with AI_ALL still
// answers the one mapped address. AI_CANONNAME with a null nodename gives no name. Hints of all zeros
// are no hints. Last: a sublist freed by itself, an empty list freed, and errno (7) left by both.
#include "gai_prelude.h"
#include <errno.h>
int main(void) {
    struct addrinfo *res, *rest;
    int r;
    gai("port 0", "1.2.3.4", "0", hint(0, AF_INET, SOCK_STREAM, 0));
    gai("port 65535", "1.2.3.4", "65535", hint(0, AF_INET, SOCK_STREAM, 0));
    gai("port 00080", "1.2.3.4", "00080", hint(0, AF_INET, SOCK_STREAM, 0));
    gai("port 65536", "1.2.3.4", "65536", NULL);
    gai("port huge", "1.2.3.4", "99999999999999999999", NULL);
    gai("port 4294967376", "1.2.3.4", "4294967376", NULL);
    gai("port empty", "1.2.3.4", "", NULL);
    gai("port -1", "1.2.3.4", "-1", NULL);
    gai("port +80", "1.2.3.4", "+80", NULL);
    gai("port space", "1.2.3.4", " 80", NULL);
    gai("port 80a", "1.2.3.4", "80a", hint(AI_NUMERICSERV, AF_UNSPEC, 0, 0));
    gai("null node port 0", NULL, "0", hint(0, AF_INET, SOCK_DGRAM, 0));

    gai("scope 3", "fe80::1%3", "80", hint(0, AF_UNSPEC, SOCK_STREAM, 0));
    gai("scope 0", "fe80::1%0", NULL, hint(0, AF_INET6, SOCK_STREAM, 0));
    gai("scope max", "fe80::1%2147483647", NULL, hint(0, AF_UNSPEC, SOCK_STREAM, 0));
    gai("scope past max", "fe80::1%2147483648", NULL, NULL);
    gai("scope empty", "fe80::1%", NULL, NULL);
    gai("scope name", "fe80::1%eth0", NULL, NULL);
    gai("scope on inet", "1.2.3.4%1", NULL, NULL);
    gai("scope as inet", "fe80::1%3", NULL, hint(0, AF_INET, 0, 0));
    gai("node empty", "", "80", NULL);
    gai("node long", "1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1:1", NULL, NULL);
    gai("node 45 bytes", "0000:0000:0000:0000:0000:ffff:255.255.255.255", NULL, hint(0, 0, SOCK_STREAM, 0));
    gai("node 46 bytes", "0000:0000:0000:0000:0000:ffff:255.255.255.2555", NULL, NULL);

    gai("a.b", "127.1", NULL, hint(0, 0, SOCK_STREAM, 0));
    gai("a.b.c", "1.2.65535", NULL, hint(0, 0, SOCK_STREAM, 0));
    gai("a", "4294967295", NULL, hint(0, 0, SOCK_STREAM, 0));
    gai("a.b max", "1.16777215", NULL, hint(AI_NUMERICHOST, 0, SOCK_STREAM, 0));
    gai("hex", "0x7F000001", NULL, hint(0, 0, SOCK_STREAM, 0));
    gai("hex and octal parts", "0xa.010.0X0.0", NULL, hint(0, 0, SOCK_STREAM, 0));
    gai("zero", "0", NULL, hint(0, 0, SOCK_STREAM, 0));
    gai("mapped a.b", "127.1", NULL, hint(AI_V4MAPPED, AF_INET6, SOCK_STREAM, 0));
    gai("d 256", "1.2.3.256", NULL, NULL);
    gai("a 256", "256.2.3.4", NULL, NULL);
    gai("c 65536", "1.2.65536", NULL, NULL);
    gai("b 16777216", "1.16777216", NULL, NULL);
    gai("a 4294967296", "4294967296", NULL, NULL);
    gai("five parts", "1.2.3.4.5", NULL, NULL);
    gai("empty part", "1..2", NULL, NULL);
    gai("ending dot", "1.2.3.", NULL, NULL);
    gai("0x alone", "0x", NULL, NULL);
    gai("octal 8", "08", NULL, NULL);
    gai("hex digit in decimal", "1a", NULL, NULL);
    gai("space", " 1.2.3.4", NULL, NULL);

    gai("stream tcp", "1.2.3.4", "80", hint(0, AF_UNSPEC, SOCK_STREAM, IPPROTO_TCP));
    gai("stream udp", "1.2.3.4", "80", hint(0, AF_UNSPEC, SOCK_STREAM, IPPROTO_UDP));
    gai("dgram tcp", "1.2.3.4", "80", hint(0, AF_UNSPEC, SOCK_DGRAM, IPPROTO_TCP));
    gai("any udp", "1.2.3.4", "80", hint(0, AF_UNSPEC, 0, IPPROTO_UDP));
    gai("any tcp", "::1", "80", hint(0, AF_UNSPEC, 0, IPPROTO_TCP));
    gai("any icmp", "1.2.3.4", NULL, hint(0, AF_UNSPEC, 0, IPPROTO_ICMP));
    gai("any icmp service", "1.2.3.4", "80", hint(0, AF_UNSPEC, 0, IPPROTO_ICMP));
    gai("raw 0", "1.2.3.4", NULL, hint(0, AF_UNSPEC, SOCK_RAW, 0));
    gai("raw service", "1.2.3.4", "80", hint(AI_NUMERICSERV, AF_UNSPEC, SOCK_RAW, 0));
    gai("raw service name", "1.2.3.4", "http", hint(AI_NUMERICSERV, AF_UNSPEC, SOCK_RAW, 0));
    gai("seqpacket", "::1", "80", hint(0, AF_UNSPEC, SOCK_SEQPACKET, 132));

    gai("v4mapped unspec", "1.2.3.4", NULL, hint(AI_V4MAPPED, AF_UNSPEC, SOCK_STREAM, 0));
    gai("v4mapped inet", "1.2.3.4", NULL, hint(AI_V4MAPPED, AF_INET, SOCK_STREAM, 0));
    gai("v4mapped v6", "::1", NULL, hint(AI_V4MAPPED, AF_INET6, SOCK_STREAM, 0));
    gai("v4mapped all", "1.2.3.4", NULL, hint(AI_V4MAPPED | AI_ALL, AF_INET6, SOCK_STREAM, 0));
    gai("all alone", "1.2.3.4", NULL, hint(AI_ALL, AF_INET6, SOCK_STREAM, 0));
    gai("v4mapped null node", NULL, "5", hint(AI_V4MAPPED, AF_INET6, SOCK_STREAM, 0));
    gai("canonname null node", NULL, "5", hint(AI_CANONNAME, AF_INET, SOCK_STREAM, 0));
    gai("canonname scope", "fe80::1%4", NULL, hint(AI_CANONNAME, AF_INET6, SOCK_DGRAM, 0));
    gai("zero hints", "1.2.3.4", NULL, hint(0, 0, 0, 0));
    gai("every flag but addrconfig", "1.2.3.4", "1",
        hint(AI_PASSIVE | AI_CANONNAME | AI_NUMERICHOST | AI_NUMERICSERV | AI_V4MAPPED | AI_ALL, AF_INET, SOCK_STREAM, 0));

    r = getaddrinfo(NULL, "9", hint(AI_CANONNAME, AF_UNSPEC, 0, 0), &res);
    rest = res->ai_next->ai_next;
    res->ai_next->ai_next = NULL;
    printf("%d %d\n", r, rest->ai_family == AF_INET6 && rest->ai_next->ai_next == NULL);
    errno = 7;
    freeaddrinfo(rest);
    gai_show(res); gai_show(res->ai_next);
    freeaddrinfo(res);
    freeaddrinfo(NULL);
    printf("%d\n", errno);
    return 0;
}
