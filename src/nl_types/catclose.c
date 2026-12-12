/* catclose: closes the message catalog catd. catopen opens no catalog, so no catd is valid: it
   answers -1 with errno EBADF (POSIX.1-2024 catclose). */
#include <errno.h>
#include <nl_types.h>

int catclose(nl_catd catd)
{
    (void)catd;
    errno = EBADF;
    return -1;
}
