// sys/resource.h, sys/times.h, sys/utsname.h and sys/wait.h, included before anything else, and
// stdlib.h after them with the same status macros: a status decodes as an exit (its status), a
// terminating signal (with or without a core), a stop (its signal) or a continuing, and as exactly
// one of them; the options are bits of their own (WSTOPPED is WUNTRACED's); the id types P_ALL,
// P_PID, P_PGID; pid_t signed and id_t unsigned; the seven resources 0 to 6, the three PRIO_ names
// distinct, RUSAGE_SELF and RUSAGE_CHILDREN distinct; clock_t fields in struct tms; a 64-bit
// tv_sec.
#include <sys/resource.h>
#include <sys/times.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include "test.h"
#include "fd_prelude.h"
static void kind(int s) { pd(WIFEXITED(s)); pd(WIFSIGNALED(s)); pd(WIFSTOPPED(s)); pd(WIFCONTINUED(s)); }
int main(void) {
    struct tms t;
    struct rusage u;
    siginfo_t si;
    idtype_t it = P_PGID;
    int st = -1;

    kind(0x0300); pd(WEXITSTATUS(0x0300)); kind(0); pd(WEXITSTATUS(0)); eol();
    kind(9); pd(WTERMSIG(9)); pd(WCOREDUMP(9)); kind(0x89); pd(WTERMSIG(0x89)); pd(WCOREDUMP(0x89)); eol();
    kind(0x137F); pd(WSTOPSIG(0x137F)); kind(st); eol();
    pd(WNOHANG); pd(WUNTRACED); pd(WSTOPPED); pd(WEXITED); pd(WCONTINUED); pd(WNOWAIT); eol();
    pd(P_ALL); pd(P_PID); pd(it); pd((pid_t)-1 < 0); pd((id_t)-1 > 0); pd(sizeof(pid_t) == sizeof(int)); pd(sizeof si.si_pid == sizeof(pid_t)); eol();
    pd(RLIMIT_CORE); pd(RLIMIT_CPU); pd(RLIMIT_DATA); pd(RLIMIT_FSIZE); pd(RLIMIT_NOFILE); pd(RLIMIT_STACK); pd(RLIMIT_AS); eol();
    pd(PRIO_PROCESS); pd(PRIO_PGRP); pd(PRIO_USER); pd(RUSAGE_SELF); pd(RUSAGE_CHILDREN); eol();
    pd(sizeof t.tms_utime == sizeof(clock_t)); pd(sizeof t == 4 * sizeof(clock_t)); pd(sizeof u.ru_utime.tv_sec); pd(sizeof u.ru_utime.tv_usec == sizeof(long));
    pd(sizeof(struct utsname)); eol();
    return 0;
}
