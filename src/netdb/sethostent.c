/* sethostent: open the hosts database at its start (POSIX.1-2024 endhostent).
   The database is empty and nothing is opened: it does nothing. */
#include <netdb.h>

void sethostent(int stayopen)
{
    (void)stayopen;
}
