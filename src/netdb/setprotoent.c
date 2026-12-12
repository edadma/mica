/* setprotoent: open the protocols database at its start (POSIX.1-2024 endprotoent, docs/libc.md
   § Sockets). The database is empty and nothing is opened: it does nothing. */
#include <netdb.h>

void setprotoent(int stayopen)
{
    (void)stayopen;
}
