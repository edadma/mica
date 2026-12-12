/* setpwent: goes back to the start of the user database (POSIX.1-2024 setpwent, docs/libc.md
   § Databases and loading). The database is empty and has no position to reset. */
#include <pwd.h>

void setpwent(void)
{
}
