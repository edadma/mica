/* endprotoent: close the protocols database (POSIX.1-2024 endprotoent, docs/libc.md § Sockets).
   Nothing is open: it does nothing. */
#include <netdb.h>

void endprotoent(void)
{
}
