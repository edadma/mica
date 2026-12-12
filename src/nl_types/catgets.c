/* catgets: the message msg_id of the set set_id in the catalog catd, or s where it cannot be read.
   catopen opens no catalog, so no catd is a catalog open for reading: the answer is s, with errno
   EBADF (POSIX.1-2024 catgets). */
#include <errno.h>
#include <nl_types.h>

char *catgets(nl_catd catd, int set_id, int msg_id, const char *s)
{
    (void)catd;
    (void)set_id;
    (void)msg_id;
    errno = EBADF;
    return (char *)s;
}
