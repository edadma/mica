/* setegid: sets the process's effective group id (POSIX.1-2024). To 0, which it is, it changes
   nothing and answers 0; to any other it would take privileges the process has not: -1 with
   EPERM. */
#include <unistd.h>
#include <errno.h>

int setegid(gid_t gid)
{
    if (gid != 0) {
        errno = EPERM;
        return -1;
    }
    return 0;
}
