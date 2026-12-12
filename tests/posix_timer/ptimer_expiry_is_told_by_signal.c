// A SIGEV_SIGNAL timer's expiry is told where the library waits: pause ends with EINTR once the
// signal's handler has run, given si_code SI_TIMER and the sigevent's value, after the timer's time;
// a periodic timer is told once a period; sigwaitinfo and sigtimedwait take a blocked one, and a
// sigtimedwait whose own time comes first is EAGAIN. A null sigevent sends SIGALRM with the timer's
// id as the value. An absolute time is waited for as one; a CLOCK_REALTIME timer, its clock read in
// whole seconds, is told once that clock reads the expiry, after more than the interval less a
// second; a CLOCK_PROCESS_CPUTIME_ID timer as a CLOCK_MONOTONIC one. An ignored signal tells nothing
// and ends no wait. Each wait's length prints as seconds and tenths.
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static int r;
static struct timespec start;
static void h(int sig, siginfo_t *si, void *uc) { (void)uc; ps("h"); pd(sig); pd(si->si_code); pd(si->si_value.sival_int); }
static void set(struct itimerspec *v, long vs, long vn, long is, long in) {
    v->it_value.tv_sec = vs; v->it_value.tv_nsec = vn; v->it_interval.tv_sec = is; v->it_interval.tv_nsec = in;
}
static void from(void) { clock_gettime(CLOCK_MONOTONIC, &start); }
static long long since(void) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (now.tv_sec - start.tv_sec) * 1000000000LL + now.tv_nsec - start.tv_nsec;
}
static void took(void) { long long n = since(); pd((int)(n / 1000000000LL)); pd((int)(n % 1000000000LL / 100000000LL)); }
int main(void) {
    struct sigaction a;
    struct sigevent ev;
    struct itimerspec v;
    struct timespec t, rs, re;
    sigset_t m;
    siginfo_t si;
    timer_t id, d, rt, cpu;
    long long n;

    memset(&a, 0, sizeof a); a.sa_sigaction = h; a.sa_flags = SA_SIGINFO; sigemptyset(&a.sa_mask);
    sigaction(SIGUSR1, &a, NULL);
    memset(&ev, 0, sizeof ev); ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = SIGUSR1; ev.sigev_value.sival_int = 42;
    timer_create(CLOCK_MONOTONIC, &ev, &id);

    set(&v, 1, 0, 0, 0); from(); E(timer_settime(id, 0, &v, NULL)); E(pause()); took();
    memset(&v, 0x55, sizeof v); timer_gettime(id, &v); pd(v.it_value.tv_sec == 0 && v.it_value.tv_nsec == 0); eol();
    set(&v, 0, 500000000L, 1, 0); from(); E(timer_settime(id, 0, &v, NULL)); eol();
    E(pause()); E(pause()); E(pause()); took(); pd(timer_getoverrun(id)); eol();
    set(&v, 0, 0, 0, 0); timer_settime(id, 0, &v, NULL);

    sigemptyset(&m); sigaddset(&m, SIGALRM); sigaddset(&m, SIGUSR2); sigprocmask(SIG_BLOCK, &m, NULL);
    sigemptyset(&m); sigaddset(&m, SIGALRM);
    timer_create(CLOCK_MONOTONIC, NULL, &d);
    set(&v, 0, 500000000L, 0, 0); from(); timer_settime(d, 0, &v, NULL);
    E(sigwaitinfo(&m, &si)); pd(si.si_signo); pd(si.si_code); pd(si.si_value.sival_int == d); took(); eol();
    set(&v, 1, 0, 0, 0); from(); timer_settime(d, 0, &v, NULL);
    t.tv_sec = 0; t.tv_nsec = 500000000L; E(sigtimedwait(&m, &si, &t)); took();
    t.tv_sec = 1; t.tv_nsec = 0; E(sigtimedwait(&m, &si, &t)); pd(si.si_code); took(); eol();

    clock_gettime(CLOCK_MONOTONIC, &t); t.tv_sec += 1; t.tv_nsec += 500000000L;
    if (t.tv_nsec >= 1000000000L) { t.tv_nsec -= 1000000000L; t.tv_sec++; }
    v.it_value = t; v.it_interval.tv_sec = 0; v.it_interval.tv_nsec = 0;
    from(); E(timer_settime(id, TIMER_ABSTIME, &v, NULL)); E(pause()); took(); eol();

    ev.sigev_signo = SIGUSR2; ev.sigev_value.sival_int = 7; timer_create(CLOCK_REALTIME, &ev, &rt);
    sigemptyset(&m); sigaddset(&m, SIGUSR2);
    clock_gettime(CLOCK_REALTIME, &rs); set(&v, 2, 0, 0, 0); from(); E(timer_settime(rt, 0, &v, NULL));
    E(sigwaitinfo(&m, &si)); pd(si.si_code); pd(si.si_value.sival_int); n = since(); clock_gettime(CLOCK_REALTIME, &re);
    pd((int)(re.tv_sec - rs.tv_sec)); pd(n > 1000000000LL && n <= 2000000000LL); eol();

    ev.sigev_signo = SIGUSR1; ev.sigev_value.sival_int = 43; timer_create(CLOCK_PROCESS_CPUTIME_ID, &ev, &cpu);
    set(&v, 1, 0, 0, 0); from(); E(timer_settime(cpu, 0, &v, NULL)); E(pause()); took(); eol();

    signal(SIGUSR1, SIG_IGN);
    set(&v, 1, 0, 0, 0); timer_settime(id, 0, &v, NULL); from();
    sigemptyset(&m); sigaddset(&m, SIGALRM); t.tv_sec = 2; t.tv_nsec = 0; E(sigtimedwait(&m, &si, &t)); took();
    memset(&v, 0x55, sizeof v); timer_gettime(id, &v); pd(v.it_value.tv_sec == 0 && v.it_value.tv_nsec == 0); eol();
    return 0;
}
