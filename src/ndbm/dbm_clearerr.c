/* dbm_clearerr: clears a database's error condition (POSIX.1-2024 dbm_clearerr, docs/libc.md
   § Databases and loading). No database is ever open, so there is none to clear: 0. */
#include <ndbm.h>

int dbm_clearerr(DBM *db)
{
    (void)db;
    return 0;
}
