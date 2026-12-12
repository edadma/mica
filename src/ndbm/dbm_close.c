/* dbm_close: closes a database (POSIX.1-2024 dbm_close, docs/libc.md § Databases and loading). No
   database is ever open, so there is nothing to close. */
#include <ndbm.h>

void dbm_close(DBM *db)
{
    (void)db;
}
