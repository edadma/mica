/* getprotoent: the next entry of the protocols database (POSIX.1-2024 endprotoent, docs/libc.md
   § Sockets). The database is empty: a null pointer, the end of it. */
#include <netdb.h>
#include <stddef.h>

struct protoent *getprotoent(void)
{
    return NULL;
}
