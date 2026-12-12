/* getgrent: the next entry of the group database (POSIX.1-2024 getgrent, docs/libc.md § Databases
   and loading). The database is empty, so the end is reached at once: a null pointer, errno as it
   was. */
#include <grp.h>

struct group *getgrent(void)
{
    return 0;
}
