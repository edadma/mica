// timer_settime arms a timer for an interval from its clock's reading now, or with TIMER_ABSTIME for
// a reading of it, with a period or none, and with it_value 0 disarms it (its period 0), writing
// what timer_gettime would have answered before into *ovalue. timer_gettime answers the time to the
// next expiry and the period: 0 for a timer never armed, or whose one expiry has passed, or that is
// disarmed; a periodic timer's expiries passed are passed by whole periods; an absolute time already
// passed expires at once. timer_settime is EINVAL, the timer as it was, for a flag other than
// TIMER_ABSTIME and, arming, a negative tv_sec or a tv_nsec outside [0, 1e9) in either time; a
// disarming one's interval is not looked at. On CLOCK_REALTIME, read in whole seconds, the time left
// is the expiry less that reading; CLOCK_PROCESS_CPUTIME_ID's is CLOCK_MONOTONIC's. SIGEV_NONE
// timers throughout, so nothing is told. Each time prints as seconds and tenths.
#include "test.h"
#include "fd_prelude.h"
#include <signal.h>
#include <time.h>
#include <errno.h>
#define E(x) (errno = 0, r = (x), pd(r), pd(errno))
static int r;
static void put(const struct itimerspec *v) {
    pd(v->it_value.tv_sec); pd(v->it_value.tv_nsec / 100000000); pd(v->it_interval.tv_sec); pd(v->it_interval.tv_nsec / 100000000);
}
static void show(timer_t id) { struct itimerspec v; memset(&v, 0x55, sizeof v); E(timer_gettime(id, &v)); put(&v); }
static void set(struct itimerspec *v, long vs, long vn, long is, long in) {
    v->it_value.tv_sec = vs; v->it_value.tv_nsec = vn; v->it_interval.tv_sec = is; v->it_interval.tv_nsec = in;
}
static void sleep_for(long s, long ns) { struct timespec t; t.tv_sec = s; t.tv_nsec = ns; nanosleep(&t, NULL); }
int main(void) {
    struct sigevent ev;
    struct itimerspec v, o;
    struct timespec now;
    timer_t t, rt, cpu;

    memset(&ev, 0, sizeof ev); ev.sigev_notify = SIGEV_NONE;
    timer_create(CLOCK_MONOTONIC, &ev, &t);
    show(t); eol();
    set(&v, 5, 0, 0, 0); memset(&o, 0x55, sizeof o); E(timer_settime(t, 0, &v, &o)); put(&o); show(t); eol();
    set(&v, 1, 0, 2, 0); E(timer_settime(t, 0, &v, &o)); put(&o); eol();
    sleep_for(1, 500000000L); show(t); sleep_for(2, 0); show(t); eol();
    set(&v, 0, 500000000L, 0, 0); E(timer_settime(t, 0, &v, NULL)); sleep_for(1, 0); show(t); eol();
    set(&v, 0, 1, 0, 0); E(timer_settime(t, 0, &v, NULL)); show(t); eol();
    set(&v, 10, 0, 0, 0); timer_settime(t, 0, &v, NULL);
    set(&v, 0, 0, 3, 0); E(timer_settime(t, 0, &v, &o)); put(&o); show(t); eol();

    clock_gettime(CLOCK_MONOTONIC, &now);
    set(&v, now.tv_sec + 3, now.tv_nsec, 0, 0); E(timer_settime(t, TIMER_ABSTIME, &v, NULL)); show(t); eol();
    set(&v, 1, 0, 0, 0); E(timer_settime(t, TIMER_ABSTIME, &v, NULL)); show(t); eol();
    set(&v, 0, 1, 10, 0); E(timer_settime(t, TIMER_ABSTIME, &v, NULL));
    timer_gettime(t, &o); pd(o.it_value.tv_sec < 10); pd(o.it_value.tv_sec > 0 || o.it_value.tv_nsec > 0); pd(o.it_interval.tv_sec);
    clock_gettime(CLOCK_MONOTONIC, &now); pd((now.tv_sec + o.it_value.tv_sec + (now.tv_nsec + o.it_value.tv_nsec) / 1000000000L) % 10); eol();

    set(&v, 7, 0, 0, 0); timer_settime(t, 0, &v, NULL);
    E(timer_settime(t, 2, &v, NULL)); E(timer_settime(t, TIMER_ABSTIME | 4, &v, NULL));
    set(&v, 1, 1000000000L, 0, 0); E(timer_settime(t, 0, &v, NULL));
    set(&v, 1, -1, 0, 0); E(timer_settime(t, 0, &v, NULL));
    set(&v, -1, 0, 0, 0); E(timer_settime(t, 0, &v, NULL));
    set(&v, 1, 0, 0, 1000000000L); E(timer_settime(t, 0, &v, NULL));
    set(&v, 1, 0, -1, 0); E(timer_settime(t, TIMER_ABSTIME, &v, NULL)); eol();
    show(t); set(&v, 0, 0, 0, 1000000000L); E(timer_settime(t, 0, &v, NULL)); show(t); eol();

    timer_create(CLOCK_REALTIME, &ev, &rt);
    set(&v, 3, 0, 0, 0); E(timer_settime(rt, 0, &v, NULL)); show(rt);
    set(&v, 2, 500000000L, 1, 0); E(timer_settime(rt, 0, &v, NULL)); show(rt); eol();
    set(&v, 1, 0, 0, 0); timer_settime(rt, 0, &v, NULL); sleep_for(1, 200000000L); show(rt); eol();
    clock_gettime(CLOCK_REALTIME, &now);
    set(&v, now.tv_sec + 4, 0, 0, 0); E(timer_settime(rt, TIMER_ABSTIME, &v, NULL)); show(rt); eol();

    timer_create(CLOCK_PROCESS_CPUTIME_ID, &ev, &cpu);
    set(&v, 2, 0, 0, 300000000L); E(timer_settime(cpu, 0, &v, NULL)); show(cpu); eol();
    return 0;
}
