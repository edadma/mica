/* getpriority: the nice value of a process, a process group or a user's processes — who names
   which, 0 the caller's own (POSIX.1-2024). The one process is process 1, in group 1, of user 0, so
   those and 0 answer its nice value, the one nice keeps; any other who names nothing, -1 with ESRCH,
   and a which that is none of the three is -1 with EINVAL. The value is never negative here, so a
   -1 answered is always the failure. */
#include <sys/resource.h>
#include <unistd.h>
#include <errno.h>
#include "__nice.h"

int getpriority(int which, id_t who)
{
    if (which != PRIO_PROCESS && which != PRIO_PGRP && which != PRIO_USER) {
        errno = EINVAL;
        return -1;
    }
    if (who != 0 && (which == PRIO_USER || who != (id_t)getpid())) {
        errno = ESRCH;
        return -1;
    }
    return __yalibc_nice;
}
