/* endpwent: closes the user database (POSIX.1-2024 endpwent, docs/libc.md § Databases and loading).
   The database is never open, so there is nothing to close. */
#include <pwd.h>

void endpwent(void)
{
}
