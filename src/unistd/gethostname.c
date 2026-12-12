/* gethostname: stores the host's name in name, of namelen bytes, and answers 0 (POSIX.1-2024). The
   name is "localhost", the one host there is. Where namelen is too small for the name and its null
   byte the name is cut to namelen bytes with no null byte after them, which POSIX leaves
   unspecified. */
#include <unistd.h>

int gethostname(char *name, size_t namelen)
{
    static const char host[] = "localhost";
    size_t i;

    for (i = 0; i < namelen && i < sizeof host; i++)
        name[i] = host[i];
    return 0;
}
