/* setgrent: goes back to the start of the group database (POSIX.1-2024 setgrent, docs/libc.md
   § Databases and loading). The database is empty and has no position to reset. */
#include <grp.h>

void setgrent(void)
{
}
