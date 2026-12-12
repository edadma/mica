/* endhostent: close the hosts database (POSIX.1-2024 endhostent, docs/libc.md § Sockets). Nothing is
   open: it does nothing. */
#include <netdb.h>

void endhostent(void)
{
}
