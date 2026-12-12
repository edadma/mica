/* dbm_open: opens a database (POSIX.1-2024 dbm_open, docs/libc.md § Databases and loading). No port
   keeps database files: a null pointer with errno ENOSYS, whatever the file and flags. */
#include <ndbm.h>
#include <errno.h>

DBM *dbm_open(const char *file, int open_flags, mode_t file_mode)
{
    (void)file;
    (void)open_flags;
    (void)file_mode;
    errno = ENOSYS;
    return 0;
}
