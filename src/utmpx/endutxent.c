/* endutxent: closes the user accounting database (POSIX.1-2024 endutxent, docs/libc.md § Databases
   and loading). The database is never open, so there is nothing to close. */
#include <utmpx.h>

void endutxent(void)
{
}
