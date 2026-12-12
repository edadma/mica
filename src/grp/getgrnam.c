/* getgrnam: the group database's entry for a group name (POSIX.1-2024 getgrnam, docs/libc.md
   § Databases and loading). The database is empty, so no name is found: a null pointer, errno as it
   was. */
#include <grp.h>

struct group *getgrnam(const char *name)
{
    (void)name;
    return 0;
}
