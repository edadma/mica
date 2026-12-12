/* gethostent: the next entry of the hosts database (POSIX.1-2024 endhostent).
   The database is empty: a null pointer, the end of it. */
#include <netdb.h>
#include <stddef.h>

struct hostent *gethostent(void)
{
    return NULL;
}
