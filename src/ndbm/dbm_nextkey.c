/* dbm_nextkey: a database's next key (POSIX.1-2024 dbm_nextkey, docs/libc.md § Databases and
   loading). No database is ever open, so there is no key: a datum whose dptr is a null pointer and
   whose dsize is 0. */
#include <ndbm.h>

datum dbm_nextkey(DBM *db)
{
    datum none = {0, 0};

    (void)db;
    return none;
}
