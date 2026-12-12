/* getservbyname: the services database's entry for a name and protocol (POSIX.1-2024 endservent,
   docs/libc.md § Sockets). The database is empty: a null pointer, no entry found. */
#include <netdb.h>
#include <stddef.h>

struct servent *getservbyname(const char *name, const char *proto)
{
    (void)name;
    (void)proto;
    return NULL;
}
