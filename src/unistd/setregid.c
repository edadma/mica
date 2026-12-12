/* setregid: sets the process's real and effective group ids, -1 leaving one as it is
   (POSIX.1-2024). Each is 0: naming 0 or -1 for both changes nothing and answers 0; any other id
   would take privileges the process has not, -1 with EPERM and neither changed. */
#include <unistd.h>
#include <errno.h>

int setregid(gid_t rgid, gid_t egid)
{
    if ((rgid != 0 && rgid != (gid_t)-1) || (egid != 0 && egid != (gid_t)-1)) {
        errno = EPERM;
        return -1;
    }
    return 0;
}
