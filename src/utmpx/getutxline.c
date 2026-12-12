/* getutxline: the next login or user process entry on a line (POSIX.1-2024 getutxline, docs/libc.md
   § Databases and loading). The database has no entry, so none matches: a null pointer, errno as it
   was. */
#include <utmpx.h>

struct utmpx *getutxline(const struct utmpx *line)
{
    (void)line;
    return 0;
}
