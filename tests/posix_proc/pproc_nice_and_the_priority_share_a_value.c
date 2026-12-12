// The nice value starts at 0 and nice, getpriority and setpriority keep the one value: nice adds to
// it, stopping at NZERO - 1 (19) however large the increment, and a negative increment is EPERM (1)
// with the value as it was. getpriority answers it for process 0 or 1, group 0 or 1 and user 0;
// another who is ESRCH (3), a which that is none EINVAL (22), before who is looked at. setpriority
// sets it — the same value or a higher, one past 19 held to 19 — and a lower one is EACCES (13).
#include "test.h"
#include "fd_prelude.h"
#include <unistd.h>
#include <sys/resource.h>
#include <limits.h>
#include <errno.h>
#define E(x) (errno = 0, r = (int)(x), pd(r), pd(errno))
int main(void) {
    int r;

    pd(NZERO); E(nice(0)); E(getpriority(PRIO_PROCESS, 0)); eol();
    E(nice(5)); E(nice(0)); E(nice(-1)); E(nice(0)); eol();
    E(getpriority(PRIO_PROCESS, 0)); E(getpriority(PRIO_PROCESS, 1)); E(getpriority(PRIO_PGRP, 0)); E(getpriority(PRIO_PGRP, 1));
    E(getpriority(PRIO_USER, 0)); eol();
    E(getpriority(PRIO_PROCESS, 2)); E(getpriority(PRIO_PGRP, 2)); E(getpriority(PRIO_USER, 1)); E(getpriority(3, 0));
    E(getpriority(-1, 0)); E(getpriority(3, 9)); eol();
    E(setpriority(PRIO_PROCESS, 0, 5)); E(setpriority(PRIO_PROCESS, 0, 4)); E(setpriority(PRIO_PGRP, 1, -20));
    E(setpriority(PRIO_USER, 0, 10)); E(nice(0)); eol();
    E(setpriority(PRIO_PROCESS, 2, 12)); E(setpriority(PRIO_USER, 1, 12)); E(setpriority(7, 0, 12)); E(setpriority(7, 2, 0));
    E(getpriority(PRIO_PROCESS, 0)); eol();
    E(nice(3)); E(nice(100)); E(setpriority(PRIO_PROCESS, 1, 100)); E(nice(0)); E(nice(1)); E(nice(32767));
    E(setpriority(PRIO_PROCESS, 0, 19)); E(setpriority(PRIO_PROCESS, 0, 18)); eol();
    return 0;
}
