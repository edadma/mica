// The attributes object: posix_spawnattr_init gives no flag, process group 0, policy 0, priority 0
// and two empty sets; each set function's value is what its get function answers, the object
// keeping its own copy; posix_spawnattr_setflags refuses a value with a bit no flag has (EINVAL,
// returned, the flags as they were) and takes all seven at once and 0; a process group and a policy
// are kept whatever they are; destroy answers 0 and init gives the defaults again; errno is never
// touched.
#include "test.h"
#include "fd_prelude.h"
#include <spawn.h>
#include <errno.h>

/* sigismember sets errno for a number that is no signal, so the errno the test watches is put back. */
static void pset(const char *mark, const sigset_t *s) { int i, e = errno; ps(mark); for (i = 1; i < 40; i++) if (sigismember(s, i) == 1) pd(i); errno = e; }

static void show(const posix_spawnattr_t *a) {
    short f = -1; pid_t g = -1; int p = -1; struct sched_param sp; sigset_t d, m;

    sp.sched_priority = -1; sigfillset(&d); sigfillset(&m);
    pd(posix_spawnattr_getflags(a, &f)); pd(f);
    pd(posix_spawnattr_getpgroup(a, &g)); pd(g);
    pd(posix_spawnattr_getschedpolicy(a, &p)); pd(p);
    pd(posix_spawnattr_getschedparam(a, &sp)); pd(sp.sched_priority);
    pd(posix_spawnattr_getsigdefault(a, &d)); pset("d ", &d);
    pd(posix_spawnattr_getsigmask(a, &m)); pset("m ", &m);
    eol();
}

int main(void) {
    posix_spawnattr_t a;
    struct sched_param sp;
    sigset_t s;
    short f = -1; pid_t g = -1; int p = -1;

    memset(&a, 0x55, sizeof a);
    errno = 0;
    pd(posix_spawnattr_init(&a)); show(&a);

    pd(posix_spawnattr_setflags(&a, POSIX_SPAWN_SETPGROUP | POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSID));
    pd(posix_spawnattr_setpgroup(&a, 7));
    pd(posix_spawnattr_setschedpolicy(&a, 2));
    sp.sched_priority = 31; pd(posix_spawnattr_setschedparam(&a, &sp)); sp.sched_priority = 5;
    sigemptyset(&s); sigaddset(&s, SIGINT); sigaddset(&s, SIGRTMAX); pd(posix_spawnattr_setsigdefault(&a, &s));
    sigemptyset(&s); sigaddset(&s, SIGHUP); sigaddset(&s, SIGTERM); pd(posix_spawnattr_setsigmask(&a, &s)); sigfillset(&s);
    eol(); show(&a);

    pd(posix_spawnattr_setflags(&a, 128)); pd(posix_spawnattr_setflags(&a, (short)(74 | 0x4000))); pd(posix_spawnattr_setflags(&a, -1));
    pd(posix_spawnattr_getflags(&a, &f)); pd(f);
    pd(posix_spawnattr_setflags(&a, 127)); posix_spawnattr_getflags(&a, &f); pd(f);
    pd(posix_spawnattr_setflags(&a, 0)); posix_spawnattr_getflags(&a, &f); pd(f); eol();

    pd(posix_spawnattr_setpgroup(&a, -3)); posix_spawnattr_getpgroup(&a, &g); pd(g);
    pd(posix_spawnattr_setpgroup(&a, 0)); posix_spawnattr_getpgroup(&a, &g); pd(g);
    pd(posix_spawnattr_setschedpolicy(&a, -1)); posix_spawnattr_getschedpolicy(&a, &p); pd(p); eol();

    pd(posix_spawnattr_destroy(&a)); pd(posix_spawnattr_init(&a)); show(&a);
    pd(errno); eol();
    return 0;
}
