/* getgroups: stores the process's supplementary group ids in grouplist, of gidsetsize entries, and
   answers how many there are (POSIX.1-2024). There are none: 0, whatever the size, and nothing is
   stored. A negative size is not zero and is less than that count: -1 with EINVAL. */
#include <unistd.h>
#include <errno.h>

int getgroups(int gidsetsize, gid_t grouplist[])
{
    (void)grouplist;
    if (gidsetsize < 0) {
        errno = EINVAL;
        return -1;
    }
    return 0;
}
