/* getnetent: the next entry of the networks database (POSIX.1-2024 endnetent, docs/libc.md
   § Sockets). The database is empty: a null pointer, the end of it. */
#include <netdb.h>
#include <stddef.h>

struct netent *getnetent(void)
{
    return NULL;
}
