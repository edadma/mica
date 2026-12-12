/* getpwnam_r: the user database's entry for a login name, written into the caller's structure and
   buffer (POSIX.1-2024 getpwnam_r, docs/libc.md § Databases and loading). The database is empty, so no
   name is found: 0 with a null pointer in *result, the structure and the buffer left as they were. */
#include <pwd.h>

int getpwnam_r(const char *name, struct passwd *pwd, char *buffer, size_t bufsize, struct passwd **result)
{
    (void)name;
    (void)pwd;
    (void)buffer;
    (void)bufsize;
    *result = 0;
    return 0;
}
