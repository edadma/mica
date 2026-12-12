/* getlogin_r: getlogin's name stored in name, of namesize bytes (POSIX.1-2024). The process has no
   controlling terminal: it answers ENXIO, the error itself, storing nothing and leaving errno
   alone. */
#include <unistd.h>
#include <errno.h>

int getlogin_r(char *name, size_t namesize)
{
    (void)name;
    (void)namesize;
    return ENXIO;
}
