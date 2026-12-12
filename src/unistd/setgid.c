/* setgid: sets the process's group ids (POSIX.1-2024). To 0, the id the real, effective and saved
   ones already are, it changes nothing and answers 0; to any other it would take privileges the
   process has not: -1 with EPERM. */
#include <unistd.h>
#include <errno.h>

int setgid(gid_t gid)
{
    if (gid != 0) {
        errno = EPERM;
        return -1;
    }
    return 0;
}
