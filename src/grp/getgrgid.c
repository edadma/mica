/* getgrgid: the group database's entry for a group id (POSIX.1-2024 getgrgid, docs/libc.md
   § Databases and loading). The database is empty, so no id is found: a null pointer, errno as it
   was. */
#include <grp.h>

struct group *getgrgid(gid_t gid)
{
    (void)gid;
    return 0;
}
