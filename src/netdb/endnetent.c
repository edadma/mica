/* endnetent: close the networks database (POSIX.1-2024 endnetent, docs/libc.md § Sockets). Nothing is
   open: it does nothing. */
#include <netdb.h>

void endnetent(void)
{
}
