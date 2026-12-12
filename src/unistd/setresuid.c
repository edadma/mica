/* setresuid: sets the process's real, effective and saved user ids, -1 leaving one as it is
   (POSIX.1-2024). Each is 0: naming 0 or -1 for all three changes nothing and answers 0; any other
   id would take privileges the process has not, -1 with EPERM and none changed. */
#include <unistd.h>
#include <errno.h>

int setresuid(uid_t ruid, uid_t euid, uid_t suid)
{
    if ((ruid != 0 && ruid != (uid_t)-1) || (euid != 0 && euid != (uid_t)-1) || (suid != 0 && suid != (uid_t)-1)) {
        errno = EPERM;
        return -1;
    }
    return 0;
}
