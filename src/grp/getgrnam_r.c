/* getgrnam_r: the group database's entry for a group name, written into the caller's structure and
   buffer (POSIX.1-2024 getgrnam_r, docs/libc.md § Databases and loading). The database is empty, so no
   name is found: 0 with a null pointer in *result, the structure and the buffer left as they were. */
#include <grp.h>

int getgrnam_r(const char *name, struct group *grp, char *buffer, size_t bufsize, struct group **result)
{
    (void)name;
    (void)grp;
    (void)buffer;
    (void)bufsize;
    *result = 0;
    return 0;
}
