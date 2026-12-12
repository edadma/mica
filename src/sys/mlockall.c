/* mlockall: keeps every page of the process in memory, those mapped now (MCL_CURRENT), those mapped
   later (MCL_FUTURE) or both (POSIX.1-2024). Memory is never paged out, so they are and will be
   resident, and it answers 0; flags of 0 or with a bit that is neither answer -1 with errno
   EINVAL. */
#include <sys/mman.h>
#include <errno.h>

int mlockall(int flags)
{
    if (flags == 0 || (flags & ~(MCL_CURRENT | MCL_FUTURE)) != 0) {
        errno = EINVAL;
        return -1;
    }
    return 0;
}
