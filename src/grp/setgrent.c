/* setgrent: goes back to the start of the group database (POSIX.1-2024 setgrent, README.md
   § Databases and loading). The database is empty and has no position to reset. */
#include <grp.h>

void setgrent(void)
{
}
