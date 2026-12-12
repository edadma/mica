/* dbm_delete: deletes a key and its content (POSIX.1-2024 dbm_delete, docs/libc.md § Databases and
   loading). No database is ever open, so nothing is deleted: -1, the failure the page gives, with
   errno as it was. */
#include <ndbm.h>

int dbm_delete(DBM *db, datum key)
{
    (void)db;
    (void)key;
    return -1;
}
