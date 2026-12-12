/* setkey: sets errno to ENOSYS and keeps no key (POSIX.1-2024: "the functionality is not supported
   on this implementation"; it has no return value, so a caller sets errno to 0 first and reads it
   after). */
#include <stdlib.h>
#include <errno.h>

void setkey(const char *key)
{
    (void)key;
    errno = ENOSYS;
}
