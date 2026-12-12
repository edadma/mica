/* pututxline: writes an entry to the user accounting database (POSIX.1-2024 pututxline, docs/libc.md
   § Databases and loading). No port keeps the database: a null pointer with errno ENOSYS, the entry
   not written. */
#include <utmpx.h>
#include <errno.h>

struct utmpx *pututxline(const struct utmpx *utmpx)
{
    (void)utmpx;
    errno = ENOSYS;
    return 0;
}
