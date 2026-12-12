/* endgrent: closes the group database (POSIX.1-2024 endgrent, docs/libc.md § Databases and loading).
   The database is never open, so there is nothing to close. */
#include <grp.h>

void endgrent(void)
{
}
