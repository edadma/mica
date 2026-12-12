/* getutxid: the next entry whose type and id match (POSIX.1-2024 getutxid, docs/libc.md § Databases
   and loading). The database has no entry, so none matches: a null pointer, errno as it was. */
#include <utmpx.h>

struct utmpx *getutxid(const struct utmpx *id)
{
    (void)id;
    return 0;
}
