// poll and ppoll: an open descriptor, a terminal (stdin here) as much as a file, is ready for the
// reading and writing its events ask of POLLIN, POLLRDNORM, POLLOUT and POLLWRNORM; one that is not
// open is POLLNVAL whatever it asks; a negative one is passed over. With none ready the call waits
// its timeout and answers 0, a timeout that is no time being EINVAL only then; a handler that runs
// meanwhile — alarm's, or one ppoll's mask lets through — makes it EINTR, and ppoll puts the mask
// back.
#include "test.h"
#include "fd_prelude.h"
#include <poll.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static struct pollfd f[4];
static void h(int sig) { ps("h"); pd(sig); }
static void set(int i, int fd, int ev) { f[i].fd = fd; f[i].events = ev; f[i].revents = 0x7fff; }
static void rev(int n) { int i; for (i = 0; i < n; i++) pd(f[i].revents); }
static long ms(const struct timespec *a) {
    struct timespec b;

    clock_gettime(CLOCK_MONOTONIC, &b);
    return (long)(b.tv_sec - a->tv_sec) * 1000 + (b.tv_nsec - a->tv_nsec) / 1000000;
}
int main(void) {
    struct timespec t, a;
    struct sigaction sa;
    sigset_t m, e, p;
    long d;
    int r;

    set(0, 0, POLLIN); set(1, 1, POLLOUT | POLLIN | POLLPRI | POLLRDBAND | POLLWRBAND); set(2, 9, POLLIN); set(3, -1, POLLIN);
    E(poll(f, 4, -1)); rev(4); eol();
    set(0, 1, POLLRDNORM | POLLWRNORM); E(poll(f, 1, 0)); rev(1); eol();
    set(0, 9, 0); E(poll(f, 1, -1)); rev(1); eol();

    set(0, 1, 0); set(1, -5, POLLIN); clock_gettime(CLOCK_MONOTONIC, &a);
    E(poll(f, 2, 50)); rev(2); d = ms(&a); pd(d >= 50 && d < 1000); eol();
    set(0, 1, POLLPRI | POLLRDBAND | POLLWRBAND); E(poll(f, 1, 1)); rev(1); eol();
    E(poll(f, 0, 0)); E(poll(NULL, 0, 10)); eol();

    set(0, 1, 0);
    t.tv_sec = 0; t.tv_nsec = 0; E(ppoll(f, 1, &t, NULL));
    t.tv_nsec = 1000000000L; E(ppoll(f, 1, &t, NULL));
    t.tv_nsec = -1; E(ppoll(f, 1, &t, NULL));
    t.tv_sec = -1; t.tv_nsec = 0; E(ppoll(f, 1, &t, NULL)); eol();
    set(0, 1, POLLOUT); E(ppoll(f, 1, &t, NULL)); rev(1); eol();

    memset(&sa, 0, sizeof sa); sa.sa_handler = h; sigemptyset(&sa.sa_mask);
    sigaction(SIGALRM, &sa, NULL); sigaction(SIGUSR1, &sa, NULL);
    set(0, 1, 0);
    alarm(1); E(poll(f, 1, -1)); pd(alarm(0)); eol();
    alarm(1); E(poll(f, 1, 5000)); pd(alarm(0)); eol();
    alarm(5); E(poll(f, 1, 20)); pd(alarm(0)); eol();

    sigemptyset(&m); sigaddset(&m, SIGUSR1); sigprocmask(SIG_BLOCK, &m, NULL);
    sigemptyset(&e); t.tv_sec = 5; t.tv_nsec = 0;
    raise(SIGUSR1); E(ppoll(f, 1, &t, &e)); sigprocmask(SIG_BLOCK, NULL, &p); pd(p == m); eol();
    raise(SIGUSR1); set(0, 1, POLLOUT); E(ppoll(f, 1, &t, &e)); rev(1); sigprocmask(SIG_BLOCK, NULL, &p); pd(p == m); eol();
    raise(SIGUSR1); E(ppoll(f, 1, &t, &m)); sigpending(&p); pd(sigismember(&p, SIGUSR1)); eol();
    return 0;
}
