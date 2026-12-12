// FD_ZERO, FD_SET, FD_CLR and FD_ISSET keep FD_SETSIZE descriptors a bit each. select and pselect
// count each open descriptor below nfds in the read and write sets, leaving both as given, and take
// those below nfds out of the error set; a set naming a descriptor that is not open is EBADF and an
// nfds outside [0, FD_SETSIZE] EINVAL, the sets untouched. With nothing to count the call waits its
// timeout and answers 0, a timeout that is no time being EINVAL only then; a handler that runs
// meanwhile makes it EINTR, the sets untouched, and pselect puts the mask back.
#include "test.h"
#include "fd_prelude.h"
#include <sys/select.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static fd_set rs, ws, xs;
static void h(int sig) { ps("h"); pd(sig); }
static void zero(void) { FD_ZERO(&rs); FD_ZERO(&ws); FD_ZERO(&xs); }
static void one(int c, const fd_set *s) { int i; for (i = 0; i < FD_SETSIZE; i++) if (FD_ISSET(i, s)) { putchar(c); pd(i); } }
static void sets(void) { one('r', &rs); one('w', &ws); one('x', &xs); }
static long ms(const struct timespec *a) {
    struct timespec b;

    clock_gettime(CLOCK_MONOTONIC, &b);
    return (long)(b.tv_sec - a->tv_sec) * 1000 + (b.tv_nsec - a->tv_nsec) / 1000000;
}
int main(void) {
    struct timeval tv;
    struct timespec t, a;
    struct sigaction sa;
    sigset_t m, e, p;
    fd_set s;
    long d;
    int r, i, n = 0;

    memset(&s, 0xff, sizeof s); FD_ZERO(&s);
    for (i = 0; i < FD_SETSIZE; i++) n += FD_ISSET(i, &s);
    pd(FD_SETSIZE); pd(sizeof s * 8 >= FD_SETSIZE); pd(n);
    FD_SET(0, &s); FD_SET(31, &s); FD_SET(32, &s); FD_SET(63, &s); one('s', &s);
    FD_CLR(31, &s); FD_CLR(32, &s); FD_CLR(5, &s); one('s', &s); eol();

    zero(); FD_SET(0, &rs); FD_SET(1, &rs); FD_SET(11, &rs); FD_SET(1, &ws); FD_SET(2, &ws); FD_SET(2, &xs); FD_SET(12, &xs);
    E(select(3, &rs, &ws, &xs, NULL)); sets(); eol();
    zero(); FD_SET(0, &rs); FD_SET(9, &xs);
    E(select(10, &rs, NULL, &xs, NULL)); sets(); eol();
    E(select(9, &rs, NULL, &xs, NULL)); sets(); eol();
    tv.tv_sec = 0; tv.tv_usec = 0;
    E(select(-1, NULL, NULL, NULL, NULL)); E(select(FD_SETSIZE + 1, NULL, NULL, NULL, NULL)); E(select(FD_SETSIZE, NULL, NULL, NULL, &tv)); eol();

    tv.tv_usec = 50000; clock_gettime(CLOCK_MONOTONIC, &a);
    E(select(0, NULL, NULL, NULL, &tv)); d = ms(&a); pd(d >= 50 && d < 1000); pd(tv.tv_sec == 0 && tv.tv_usec == 50000); eol();
    zero(); FD_SET(1, &xs); tv.tv_usec = 1000;
    E(select(2, NULL, NULL, &xs, &tv)); sets(); eol();
    tv.tv_usec = 1000000L; E(select(0, NULL, NULL, NULL, &tv));
    tv.tv_usec = -1; E(select(0, NULL, NULL, NULL, &tv));
    tv.tv_sec = -1; tv.tv_usec = 0; E(select(0, NULL, NULL, NULL, &tv)); eol();
    zero(); FD_SET(1, &rs); E(select(2, &rs, NULL, NULL, &tv)); sets(); eol();

    memset(&sa, 0, sizeof sa); sa.sa_handler = h; sigemptyset(&sa.sa_mask);
    sigaction(SIGALRM, &sa, NULL); sigaction(SIGUSR1, &sa, NULL);
    zero(); FD_SET(1, &xs);
    alarm(1); E(select(2, NULL, NULL, &xs, NULL)); sets(); pd(alarm(0)); eol();

    t.tv_sec = 0; t.tv_nsec = 1000000L; E(pselect(0, NULL, NULL, NULL, &t, NULL));
    t.tv_nsec = 1000000000L; E(pselect(0, NULL, NULL, NULL, &t, NULL)); eol();
    sigemptyset(&m); sigaddset(&m, SIGUSR1); sigprocmask(SIG_BLOCK, &m, NULL);
    sigemptyset(&e); t.tv_sec = 5; t.tv_nsec = 0;
    raise(SIGUSR1); E(pselect(0, NULL, NULL, NULL, &t, &e)); sigprocmask(SIG_BLOCK, NULL, &p); pd(p == m); eol();
    zero(); FD_SET(2, &ws);
    raise(SIGUSR1); E(pselect(3, NULL, &ws, NULL, &t, &e)); sets(); sigprocmask(SIG_BLOCK, NULL, &p); pd(p == m); eol();
    raise(SIGUSR1); E(pselect(3, NULL, &ws, NULL, NULL, &m)); sigpending(&p); pd(sigismember(&p, SIGUSR1)); eol();
    return 0;
}
