/* dbm_store: stores a key and its content (POSIX.1-2024 dbm_store, docs/libc.md § Databases and
   loading). No database is ever open, so nothing is stored: -1, the failure the page gives, with errno
   as it was. */
#include <ndbm.h>

int dbm_store(DBM *db, datum key, datum content, int store_mode)
{
    (void)db;
    (void)key;
    (void)content;
    (void)store_mode;
    return -1;
}
