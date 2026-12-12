/* getnetbyaddr: the networks database's entry for a network number (POSIX.1-2024 endnetent).
The database is empty: a null pointer, no entry found. */
#include <netdb.h>
#include <stddef.h>

struct netent *getnetbyaddr(uint32_t net, int type)
{
    (void)net;
    (void)type;
    return NULL;
}
