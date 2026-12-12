/* getnetbyname: the networks database's entry for a name (POSIX.1-2024 endnetent, docs/libc.md
   § Sockets). The database is empty: a null pointer, no entry found. */
#include <netdb.h>
#include <stddef.h>

struct netent *getnetbyname(const char *name)
{
    (void)name;
    return NULL;
}
