/* getservbyport: the services database's entry for a port and protocol (POSIX.1-2024 endservent,
   docs/libc.md § Sockets). The database is empty: a null pointer, no entry found. */
#include <netdb.h>
#include <stddef.h>

struct servent *getservbyport(int port, const char *proto)
{
    (void)port;
    (void)proto;
    return NULL;
}
