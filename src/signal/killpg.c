/* killpg: sends the signal sig to the process group pgrp, as kill(-pgrp, sig) does (POSIX.1-2024).
   The one process leads the one group, whose id is its own: pgrp that id, or 0 for the caller's
   group, is the process itself; any other group answers -1 with errno ESRCH, a negative pgrp or a
   number that is neither 0 nor a signal -1 with EINVAL. */
#include <signal.h>
#include <errno.h>
#include <unistd.h>

int killpg(pid_t pgrp, int sig)
{
    if (pgrp < 0) {
        errno = EINVAL;
        return -1;
    }
    return kill(pgrp == getpid() ? 0 : -pgrp, sig);
}
