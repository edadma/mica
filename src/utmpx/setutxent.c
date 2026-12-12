/* setutxent: goes back to the start of the user accounting database (POSIX.1-2024 setutxent,
   docs/libc.md § Databases and loading). The database has no entry and no position to reset. */
#include <utmpx.h>

void setutxent(void)
{
}
