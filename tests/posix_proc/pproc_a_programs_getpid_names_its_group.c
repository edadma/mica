// A program (or a port) that supplies its own getpid keeps it, and the functions that speak of the
// process's own id follow it: with getpid answering 5, the group and session are 5, getpgid, getsid,
// setpgid, getpriority and setpriority take 5 for the process and 1 is ESRCH (3); setpgid of 5 is the session leader's EPERM (1).
#include "test.h"
#include "fd_prelude.h"
#include <unistd.h>
#include <sys/resource.h>
#include <errno.h>
#define E(x) (errno = 0, r = (int)(x), pd(r), pd(errno))
pid_t getpid(void) { return 5; }
int main(void) {
    int r;

    pd(getpgrp()); E(getpgid(5)); E(getpgid(1)); E(getsid(0)); E(getsid(1)); E(setpgid(5, 5)); E(setpgid(1, 1)); E(setpgid(0, 1)); eol();
    E(getpriority(PRIO_PROCESS, 5)); E(getpriority(PRIO_PGRP, 1)); E(setpriority(PRIO_PROCESS, 5, 3)); E(setpriority(PRIO_PGRP, 1, 4));
    E(nice(0)); eol();
    return 0;
}
