/* setreuid: sets the process's real and effective user ids, -1 leaving one as it is (POSIX.1-2024).
   Each is 0: naming 0 or -1 for both changes nothing and answers 0; any other id would take
   privileges the process has not, -1 with EPERM and neither changed. */
#include <unistd.h>
#include <errno.h>

int setreuid(uid_t ruid, uid_t euid)
{
    if ((ruid != 0 && ruid != (uid_t)-1) || (euid != 0 && euid != (uid_t)-1)) {
        errno = EPERM;
        return -1;
    }
    return 0;
}
