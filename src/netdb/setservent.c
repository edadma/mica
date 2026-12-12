/* setservent: open the services database at its start (POSIX.1-2024 endservent, docs/libc.md
   § Sockets). The database is empty and nothing is opened: it does nothing. */
#include <netdb.h>

void setservent(int stayopen)
{
    (void)stayopen;
}
