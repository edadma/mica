/* getpwuid_r: the user database's entry for a user id, written into the caller's structure and
   buffer (POSIX.1-2024 getpwuid_r, docs/libc.md § Databases and loading). The database is empty, so no
   id is found: 0 with a null pointer in *result, the structure and the buffer left as they were. */
#include <pwd.h>

int getpwuid_r(uid_t uid, struct passwd *pwd, char *buffer, size_t bufsize, struct passwd **result)
{
    (void)uid;
    (void)pwd;
    (void)buffer;
    (void)bufsize;
    *result = 0;
    return 0;
}
