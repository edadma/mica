// No resource is limited: getrlimit stores RLIM_INFINITY twice for each of the seven and is EINVAL
// (22) for any other, storing nothing; setrlimit to no limit is 0, a soft limit above the hard one
// or an unknown resource EINVAL, and any lower limit ENOSYS (38), the limits staying as they were.
// getrusage's time in the program is the processor time's microseconds, between two readings of
// CLOCK_PROCESS_CPUTIME_ID; its system time, and all of the children's, are 0; another who is
// EINVAL, storing nothing. times answers the same time in 100ths of a second — a tenth of clock()'s
// ticks — as its answer and as tms_utime, the other three 0, and it goes on with the clock. uname
// names yalibc on localhost, gethostname's name, with no release or version and the port's machine
// ("host", the test-support port's __YALIBC_MACHINE), in fields of 16.
#include "test.h"
#include "fd_prelude.h"
#include <unistd.h>
#include <sys/resource.h>
#include <sys/times.h>
#include <sys/utsname.h>
#include <time.h>
#include <errno.h>
#define E(x) (errno = 0, r = (int)(x), pd(r), pd(errno))
static long long us(time_t s, long u) { return s * 1000000LL + u; }
int main(void) {
    int r, i;
    struct rlimit l;
    struct rusage u;
    struct timespec a, b;
    struct tms t;
    struct utsname n;
    clock_t c0, c1, r1, r2;
    long long mid;
    char h[16];

    for (i = RLIMIT_CORE; i <= RLIMIT_AS; i++) {
        l.rlim_cur = l.rlim_max = 5;
        E(getrlimit(i, &l)); pd(l.rlim_cur == RLIM_INFINITY); pd(l.rlim_max == RLIM_INFINITY);
    }
    eol();
    l.rlim_cur = l.rlim_max = 5; E(getrlimit(7, &l)); E(getrlimit(-1, &l)); pd(l.rlim_cur == 5 && l.rlim_max == 5); eol();
    l.rlim_cur = l.rlim_max = RLIM_INFINITY; E(setrlimit(RLIMIT_NOFILE, &l));
    l.rlim_cur = 100; E(setrlimit(RLIMIT_NOFILE, &l));
    l.rlim_max = 100; E(setrlimit(RLIMIT_NOFILE, &l));
    l.rlim_cur = 200; E(setrlimit(RLIMIT_NOFILE, &l));
    l.rlim_cur = RLIM_INFINITY; l.rlim_max = 5; E(setrlimit(RLIMIT_NOFILE, &l));
    l.rlim_max = RLIM_INFINITY; E(setrlimit(7, &l)); E(setrlimit(-1, &l));
    l.rlim_cur = 0; E(setrlimit(RLIMIT_CORE, &l));
    E(getrlimit(RLIMIT_CORE, &l)); pd(l.rlim_cur == RLIM_INFINITY); eol();
    pd(RLIM_SAVED_MAX == RLIM_INFINITY); pd(RLIM_SAVED_CUR == RLIM_INFINITY); pd((rlim_t)-1 > 0); pd(RLIM_INFINITY == (rlim_t)-1); eol();

    memset(&u, 0x55, sizeof u);
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &a);
    E(getrusage(RUSAGE_SELF, &u));
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &b);
    mid = us(u.ru_utime.tv_sec, u.ru_utime.tv_usec);
    pd(u.ru_utime.tv_usec >= 0 && u.ru_utime.tv_usec < 1000000L); pd(u.ru_stime.tv_sec == 0 && u.ru_stime.tv_usec == 0);
    pd(us(a.tv_sec, a.tv_nsec / 1000) <= mid && mid <= us(b.tv_sec, b.tv_nsec / 1000)); pd(mid > 0); eol();
    memset(&u, 0x55, sizeof u);
    E(getrusage(RUSAGE_CHILDREN, &u));
    pd(u.ru_utime.tv_sec == 0 && u.ru_utime.tv_usec == 0 && u.ru_stime.tv_sec == 0 && u.ru_stime.tv_usec == 0); eol();
    memset(&u, 0x55, sizeof u);
    E(getrusage(1, &u)); E(getrusage(-2, &u)); pd(u.ru_utime.tv_usec == (long)(~0UL / 3) && u.ru_stime.tv_usec == (long)(~0UL / 3)); eol();

    memset(&t, 0x55, sizeof t);
    c0 = clock(); errno = 0; r1 = times(&t); c1 = clock();
    pd(r1 != (clock_t)-1); pd(errno); pd(r1 == t.tms_utime); pd(t.tms_stime == 0 && t.tms_cutime == 0 && t.tms_cstime == 0);
    pd(c0 / 10 <= r1 && r1 <= c1 / 10);
    while (clock() - c0 < 500)
        ;
    r2 = times(&t);
    pd(r2 > r1 && r2 - r1 >= 30); pd(r2 == t.tms_utime); pd(sysconf(_SC_CLK_TCK) == 100); eol();

    memset(&n, '#', sizeof n); memset(h, '#', sizeof h);
    E(uname(&n)); gethostname(h, sizeof h);
    ps(n.sysname); ps("|"); ps(n.nodename); ps("|"); ps(n.release); ps("|"); ps(n.version); ps("|"); ps(n.machine); ps("| ");
    pd(strcmp(h, n.nodename) == 0); pd(strlen(n.machine) < sizeof n.machine); pd(sizeof n.sysname); pd(sizeof n); eol();
    return 0;
}
