/* setpriority: sets the nice value of a process, a process group or a user's processes — who names
   which, 0 the caller's own — to value, held to -NZERO through NZERO - 1 (POSIX.1-2024). The one
   process is process 1, in group 1, of user 0: those and 0 set its nice value, the one nice keeps,
   and answer 0. A value below the one it has would raise its priority, which takes privileges it
   has not: -1 with EACCES. Any other who names nothing, ESRCH; a which that is none of the three,
   EINVAL. */
#include <sys/resource.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#include "__nice.h"

int setpriority(int which, id_t who, int value)
{
    int e = 0;

    if (value > NZERO - 1)
        value = NZERO - 1;
    if (which != PRIO_PROCESS && which != PRIO_PGRP && which != PRIO_USER)
        e = EINVAL;
    else if (who != 0 && (which == PRIO_USER || who != (id_t)getpid()))
        e = ESRCH;
    else if (value < __yalibc_nice)
        e = EACCES;
    if (e) {
        errno = e;
        return -1;
    }
    __yalibc_nice = value;
    return 0;
}
