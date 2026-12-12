/* getutxent: the next entry of the user accounting database (POSIX.1-2024 getutxent, docs/libc.md
   § Databases and loading). The database has no entry, so the end is reached at once: a null pointer,
   errno as it was. */
#include <utmpx.h>

struct utmpx *getutxent(void)
{
    return 0;
}
