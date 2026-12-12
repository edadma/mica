/* getgrgid_r: the group database's entry for a group id, written into the caller's structure and
   buffer (POSIX.1-2024 getgrgid_r, docs/libc.md § Databases and loading). The database is empty, so no
   id is found: 0 with a null pointer in *result, the structure and the buffer left as they were. */
#include <grp.h>

int getgrgid_r(gid_t gid, struct group *grp, char *buffer, size_t bufsize, struct group **result)
{
    (void)gid;
    (void)grp;
    (void)buffer;
    (void)bufsize;
    *result = 0;
    return 0;
}
