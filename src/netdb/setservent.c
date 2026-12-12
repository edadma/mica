/* setservent: open the services database at its start (POSIX.1-2024 endservent).
The database is empty and nothing is opened: it does nothing. */
#include <netdb.h>

void setservent(int stayopen)
{
    (void)stayopen;
}
