/* seteuid: sets the process's effective user id (POSIX.1-2024). To 0, which it is, it changes
   nothing and answers 0; to any other it would take privileges the process has not: -1 with
   EPERM. */
#include <unistd.h>
#include <errno.h>

int seteuid(uid_t uid)
{
    if (uid != 0) {
        errno = EPERM;
        return -1;
    }
    return 0;
}
