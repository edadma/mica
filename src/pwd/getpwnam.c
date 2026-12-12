/* getpwnam: the user database's entry for a login name (POSIX.1-2024 getpwnam, docs/libc.md
   § Databases and loading). The database is empty, so no name is found: a null pointer, errno as it
   was. */
#include <pwd.h>

struct passwd *getpwnam(const char *name)
{
    (void)name;
    return 0;
}
