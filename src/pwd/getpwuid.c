/* getpwuid: the user database's entry for a user id (POSIX.1-2024 getpwuid, docs/libc.md § Databases
   and loading). The database is empty, so no id is found: a null pointer, errno as it was. */
#include <pwd.h>

struct passwd *getpwuid(uid_t uid)
{
    (void)uid;
    return 0;
}
