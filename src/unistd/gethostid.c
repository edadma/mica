/* gethostid: a 32-bit identifier of the host (POSIX.1-2024): 0, the one host having none of its
   own. */
#include <unistd.h>

long gethostid(void)
{
    return 0;
}
