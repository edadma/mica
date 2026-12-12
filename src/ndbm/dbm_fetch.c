/* dbm_fetch: the content stored under a key (POSIX.1-2024 dbm_fetch, docs/libc.md § Databases and
   loading). No database is ever open, so no key is found: a datum whose dptr is a null pointer and
   whose dsize is 0. */
#include <ndbm.h>

datum dbm_fetch(DBM *db, datum key)
{
    datum none = {0, 0};

    (void)db;
    (void)key;
    return none;
}
