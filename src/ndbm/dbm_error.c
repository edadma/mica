/* dbm_error: a database's error condition (POSIX.1-2024 dbm_error, docs/libc.md § Databases and
   loading). No database is ever open, so none has an error set: 0. */
#include <ndbm.h>

int dbm_error(DBM *db)
{
    (void)db;
    return 0;
}
