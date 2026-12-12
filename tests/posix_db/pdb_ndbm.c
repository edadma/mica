// ndbm.h (POSIX.1-2024 dbm_open and the eight functions over a DBM; docs/libc.md § Databases and
// loading), with no port keeping database files. dbm_open answers a null pointer with ENOSYS for a
// file to read, one to create, an empty name, and flags of 0; errno is set afresh each time. The
// other eight are called with the null DBM that is all dbm_open gives: dbm_error and dbm_clearerr
// answer 0, dbm_store (inserting and replacing) and dbm_delete -1, dbm_fetch, dbm_firstkey and
// dbm_nextkey a datum of a null dptr and a dsize of 0, dbm_close nothing — each with errno left as it
// was (7), and the key and content they were given untouched.
#include <ndbm.h>
#include <fcntl.h>
#include <errno.h>
#include <stdio.h>
static void open_(const char *file, int flags, mode_t mode) {
    DBM *db;
    errno = 0;
    db = dbm_open(file, flags, mode);
    printf("open %d %d\n", db == NULL, errno == ENOSYS);
}
static void d(const char *what, datum v) {
    printf("%s %d %u %d\n", what, v.dptr == NULL, (unsigned)v.dsize, errno);
}
int main(void) {
    static char k[] = "key", c[] = "content";
    datum key = {k, 3}, content = {c, 7};
    DBM *db;
    open_("db", O_RDONLY, 0);
    open_("db", O_RDWR | O_CREAT, 0644);
    open_("", O_RDWR, 0);
    open_("db", 0, 0);
    errno = 7;
    db = dbm_open("db", O_RDWR, 0);
    errno = 7;
    printf("error %d %d\n", dbm_error(db), errno);
    printf("clearerr %d %d\n", dbm_clearerr(db), errno);
    printf("insert %d %d\n", dbm_store(db, key, content, DBM_INSERT), errno);
    printf("replace %d %d\n", dbm_store(db, key, content, DBM_REPLACE), errno);
    printf("delete %d %d\n", dbm_delete(db, key), errno);
    d("fetch", dbm_fetch(db, key));
    d("firstkey", dbm_firstkey(db));
    d("nextkey", dbm_nextkey(db));
    dbm_close(db);
    printf("close %d\n", errno);
    printf("given %s %u %s %u\n", (char *)key.dptr, (unsigned)key.dsize, (char *)content.dptr, (unsigned)content.dsize);
    printf("modes %d\n", DBM_INSERT != DBM_REPLACE);
    return 0;
}
