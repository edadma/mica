/* getprotobyname: the protocols database's entry for a name (POSIX.1-2024 endprotoent, docs/libc.md
   § Sockets). The database is empty: a null pointer, no entry found. */
#include <netdb.h>
#include <stddef.h>

struct protoent *getprotobyname(const char *name)
{
    (void)name;
    return NULL;
}
