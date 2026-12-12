/* getpwent: the next entry of the user database (POSIX.1-2024 getpwent, docs/libc.md § Databases and
   loading). The database is empty, so the end is reached at once: a null pointer, errno as it was. */
#include <pwd.h>

struct passwd *getpwent(void)
{
    return 0;
}
