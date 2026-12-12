// The process is 1, with no parent (0), the leader of group 1 and session 1: getpgid and getsid
// answer 1 for 0 and for 1 and ESRCH (3) for any other; setpgid of itself is EPERM (1) whatever
// the group, as for a session leader, another process ESRCH, a negative group EINVAL (22) before
// either; setsid is EPERM. Its user and group ids are 0, real, effective and saved: setting any to 0 (or, where the
// call takes it, to -1 for "as it is") is 0, to anything else EPERM with nothing changed. It has no
// supplementary groups (a negative size is EINVAL), no login name — getlogin NULL with ENXIO (6),
// getlogin_r answering ENXIO with errno alone and nothing stored — the host name "localhost", cut
// with no null byte where it does not fit, and host id 0.
#include "test.h"
#include "fd_prelude.h"
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (int)(x), pd(r), pd(errno))
int main(void) {
    int r;
    uid_t u[3] = { 9, 9, 9 };
    gid_t g[3] = { 9, 9, 9 }, gl[1] = { 9 };
    char name[16], h[16];

    pd(getpid()); pd(getppid()); pd(getpgrp()); eol();
    E(getpgid(0)); E(getpgid(1)); E(getpgid(2)); E(getpgid(-1)); eol();
    E(getsid(0)); E(getsid(1)); E(getsid(2)); E(getsid(-1)); eol();
    E(setpgid(0, 0)); E(setpgid(1, 1)); E(setpgid(0, 1)); E(setpgid(1, 0)); E(setpgid(2, 0)); E(setpgid(2, 2));
    E(setpgid(0, 2)); E(setpgid(1, -1)); E(setpgid(2, -1)); eol();
    E(setsid()); pd(getsid(0)); pd(getpgrp()); eol();

    pu(getuid()); pu(geteuid()); pu(getgid()); pu(getegid()); eol();
    E(setuid(0)); E(setuid(1)); E(seteuid(0)); E(seteuid(7)); E(setgid(0)); E(setgid(1)); E(setegid(0)); E(setegid(7)); eol();
    E(setreuid(0, 0)); E(setreuid(-1, -1)); E(setreuid(-1, 0)); E(setreuid(1, 0)); E(setreuid(0, 1)); E(setreuid(-1, 5)); eol();
    E(setregid(0, 0)); E(setregid(-1, -1)); E(setregid(-1, 0)); E(setregid(1, 0)); E(setregid(0, 1)); E(setregid(-1, 5)); eol();
    E(setresuid(0, 0, 0)); E(setresuid(-1, -1, -1)); E(setresuid(1, 0, 0)); E(setresuid(0, 1, 0)); E(setresuid(0, 0, 1));
    E(setresuid(-1, -1, 2)); eol();
    E(setresgid(0, 0, 0)); E(setresgid(-1, -1, -1)); E(setresgid(1, 0, 0)); E(setresgid(0, 1, 0)); E(setresgid(0, 0, 1));
    E(setresgid(-1, -1, 2)); eol();
    pu(getuid()); pu(geteuid()); pu(getgid()); pu(getegid()); eol();
    E(getresuid(&u[0], &u[1], &u[2])); pu(u[0]); pu(u[1]); pu(u[2]);
    E(getresgid(&g[0], &g[1], &g[2])); pu(g[0]); pu(g[1]); pu(g[2]); eol();
    E(getgroups(0, gl)); E(getgroups(8, gl)); E(getgroups(-1, gl)); pu(gl[0]); eol();

    errno = 0; pd(getlogin() == NULL); pd(errno);
    memset(name, '#', sizeof name);
    errno = 0; pd(getlogin_r(name, sizeof name)); pd(errno); pd(name[0] == '#'); pd(getlogin_r(name, 0)); eol();

    memset(h, '#', sizeof h); E(gethostname(h, sizeof h)); ps(h); eol();
    memset(h, '#', sizeof h); E(gethostname(h, 10)); pd(h[9]); pd(h[10] == '#');
    memset(h, '#', sizeof h); E(gethostname(h, 4)); pd(h[3] == 'a'); pd(h[4] == '#');
    memset(h, '#', sizeof h); E(gethostname(h, 0)); pd(h[0] == '#'); eol();
    pd(gethostid() == 0L); pd(sizeof gethostid() == sizeof(long)); eol();
    return 0;
}
