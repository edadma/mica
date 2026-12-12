/* endservent: close the services database (POSIX.1-2024 endservent, docs/libc.md § Sockets). Nothing
   is open: it does nothing. */
#include <netdb.h>

void endservent(void)
{
}
