/* getlogin: the name the user logged in with on the process's controlling terminal (POSIX.1-2024).
   The process has no controlling terminal: a null pointer with ENXIO. */
#include <unistd.h>
#include <errno.h>

char *getlogin(void)
{
    errno = ENXIO;
    return NULL;
}
