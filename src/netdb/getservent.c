/* getservent: the next entry of the services database (POSIX.1-2024 endservent).
The database is empty: a null pointer, the end of it. */
#include <netdb.h>
#include <stddef.h>

struct servent *getservent(void)
{
    return NULL;
}
