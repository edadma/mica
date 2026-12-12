// getaddrinfo's claims (POSIX.1-2024 getaddrinfo, docs/libc.md § Sockets), with no name service: a
// numeric host and port with no hints answers each socket type; a null nodename the loopback
// addresses of both families and with AI_PASSIVE the wildcard ones; the hints choose family, type
// and protocol; AI_PASSIVE is ignored with a nodename; AI_CANONNAME gives the nodename back on the
// first structure; AI_V4MAPPED maps an AF_INET address asked for as AF_INET6. Then what fails: a
// family's address asked for as the other (EAI_NONAME), a name (EAI_NONAME, with AI_NUMERICHOST or
// not), a service name (EAI_SERVICE; EAI_NONAME with AI_NUMERICSERV), both arguments null
// (EAI_NONAME), a flag, family or type that is none (EAI_BADFLAGS, EAI_FAMILY, EAI_SOCKTYPE), and
// AI_ADDRCONFIG with no address configured (EAI_NONAME).
#include "gai_prelude.h"
int main(void) {
    gai("v4 port", "127.0.0.1", "80", NULL);
    gai("v6", "::1", NULL, NULL);
    gai("null node", NULL, "8080", NULL);
    gai("passive", NULL, "8080", hint(AI_PASSIVE, AF_UNSPEC, 0, 0));
    gai("inet stream", "10.1.2.3", "443", hint(0, AF_INET, SOCK_STREAM, 0));
    gai("inet6 dgram", "2001:db8::5", "53", hint(0, AF_INET6, SOCK_DGRAM, 0));
    gai("null node inet6", NULL, "1", hint(0, AF_INET6, SOCK_STREAM, 0));
    gai("passive with node", "127.0.0.1", "22", hint(AI_PASSIVE, AF_UNSPEC, SOCK_STREAM, 0));
    gai("canonname", "192.0.2.1", NULL, hint(AI_CANONNAME, AF_UNSPEC, 0, 0));
    gai("v4mapped", "192.0.2.1", "7", hint(AI_V4MAPPED, AF_INET6, SOCK_STREAM, 0));
    gai("numeric flags", "192.0.2.9", "9", hint(AI_NUMERICHOST | AI_NUMERICSERV, AF_INET, SOCK_DGRAM, 0));
    gai("v4 as inet6", "192.0.2.1", NULL, hint(0, AF_INET6, 0, 0));
    gai("v6 as inet", "::1", NULL, hint(0, AF_INET, 0, 0));
    gai("name", "localhost", NULL, NULL);
    gai("name numerichost", "localhost", NULL, hint(AI_NUMERICHOST, AF_UNSPEC, 0, 0));
    gai("service name", "127.0.0.1", "http", NULL);
    gai("service name numericserv", "127.0.0.1", "http", hint(AI_NUMERICSERV, AF_UNSPEC, 0, 0));
    gai("both null", NULL, NULL, NULL);
    gai("bad flag", "127.0.0.1", NULL, hint(0x4000, AF_UNSPEC, 0, 0));
    gai("bad family", "127.0.0.1", NULL, hint(0, AF_UNIX, 0, 0));
    gai("bad socktype", "127.0.0.1", NULL, hint(0, AF_UNSPEC, 4, 0));
    gai("addrconfig", "127.0.0.1", NULL, hint(AI_ADDRCONFIG, AF_UNSPEC, 0, 0));
    gai("addrconfig null node", NULL, "80", hint(AI_ADDRCONFIG, AF_UNSPEC, 0, 0));
    return 0;
}
