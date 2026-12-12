/* POSIX.1-2024's ndbm.h (README.md § Databases and loading): the keyed database files. No port
   keeps one, so dbm_open answers a null pointer with errno ENOSYS and no DBM ever exists; the other
   eight functions, which only a DBM that dbm_open gave may be passed to, do nothing and answer no
   error, no datum, or a failure to store or delete. A port that keeps databases supplies all nine
   together. Each function is its own member of the library. */
#ifndef _NDBM_H
#define _NDBM_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#ifndef __YALIBC_MODE_T
#define __YALIBC_MODE_T
typedef unsigned int mode_t;
#endif

/* A key or its content: dsize bytes at dptr. */
typedef struct {
    void *dptr;
    size_t dsize;
} datum;

/* An open database; its contents are the port's. */
typedef struct __yalibc_dbm DBM;

/* dbm_store's store_mode: new entries only, or an existing entry replaced. */
#define DBM_INSERT 0
#define DBM_REPLACE 1

int dbm_clearerr(DBM *db);
void dbm_close(DBM *db);
int dbm_delete(DBM *db, datum key);
int dbm_error(DBM *db);
datum dbm_fetch(DBM *db, datum key);
datum dbm_firstkey(DBM *db);
datum dbm_nextkey(DBM *db);
DBM *dbm_open(const char *file, int open_flags, mode_t file_mode);
int dbm_store(DBM *db, datum key, datum content, int store_mode);

#endif
