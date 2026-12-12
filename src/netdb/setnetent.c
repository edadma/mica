/* setnetent: open the networks database at its start (POSIX.1-2024 endnetent, docs/libc.md
   § Sockets). The database is empty and nothing is opened: it does nothing. */
#include <netdb.h>

void setnetent(int stayopen)
{
    (void)stayopen;
}
