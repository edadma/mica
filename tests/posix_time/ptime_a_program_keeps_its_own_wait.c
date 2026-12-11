// A program (or a port) defining its own __yalibc_wait_until, the wait's hook (README.md § Porting),
// keeps it: clock_nanosleep, nanosleep and sleep call it once, with the clock and the absolute
// deadline — the time given, with TIMER_ABSTIME; else the clock's reading (here its own _clock's
// 300001 cycles, 1 s 3333 ns, and _time's 1700000000) plus the interval, carrying a second, and
// ending at the largest time_t, 999999999 ns, where the sum would pass it. What the hook answers is
// clock_nanosleep's answer, nanosleep's errno and sleep's whole count. A refused request, and
// CLOCK_PROCESS_CPUTIME_ID (ENOTSUP), never reach it. Each line: the answer, errno, the calls, the
// clock and the deadline the hook was given.
#include <errno.h>
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "clock_prelude.h"
#define MAX 9223372036854775807LL
static int called, says;
static clockid_t got_id;
static struct timespec got;
int __yalibc_wait_until(clockid_t clock_id, const struct timespec *until) { called++; got_id = clock_id; got = *until; return says; }
static unsigned long long cycles = 300001;
static long long seconds = 1700000000;
unsigned long long _clock(void) { return cycles; }
long long _time(void) { return seconds; }
static void clear(void) { called = 0; got_id = -7; got = ts(-7, -7); errno = 0; }
static void show(int r) { pd(r); pd(errno); pd(called); pd(got_id); pts(&got); eol(); }
static void cn(clockid_t id, int flags, long long s, long ns) { struct timespec q = ts(s, ns); clear(); show(clock_nanosleep(id, flags, &q, NULL)); }
static void ns(long long s, long n) { struct timespec q = ts(s, n), rem = ts(77, 77); clear(); show(nanosleep(&q, &rem)); pts(&rem); eol(); }
int main(void) {
    ns(2, 5);
    ns(0, 999996667);
    cn(CLOCK_MONOTONIC, TIMER_ABSTIME, 7, 9);
    cn(CLOCK_MONOTONIC, TIMER_ABSTIME, 0, 0);
    cn(CLOCK_REALTIME, TIMER_ABSTIME, 1700000000, 9);
    cn(CLOCK_REALTIME, 0, 3, 999999999);
    cn(CLOCK_REALTIME, 0, 0, 0);
    clear(); show((int)sleep(3));
    clear(); show((int)sleep(0));
    clear(); pu(sleep(65535)); pd(called); pts(&got); eol();
    cn(CLOCK_MONOTONIC, 0, MAX, 999999999);
    cn(CLOCK_MONOTONIC, 0, MAX - 1, 0);
    cn(CLOCK_MONOTONIC, 0, MAX - 1, 999996666);
    cn(CLOCK_MONOTONIC, 0, MAX - 1, 999996667);
    cn(CLOCK_MONOTONIC, 0, MAX - 2, 999996667);
    cn(CLOCK_MONOTONIC, 0, MAX, 0);
    seconds = -10;
    cn(CLOCK_REALTIME, 0, MAX, 0);
    seconds = 1700000000;
    cn(CLOCK_PROCESS_CPUTIME_ID, 0, 1, 0);
    cn(CLOCK_PROCESS_CPUTIME_ID, TIMER_ABSTIME, 1, 0);
    cn(3, 0, 1, 0);
    cn(CLOCK_MONOTONIC, 0, 0, -1);
    cn(CLOCK_MONOTONIC, TIMER_ABSTIME, -1, 0);
    cn(CLOCK_REALTIME, TIMER_ABSTIME, 0, 1000000000);
    ns(0, 1000000000);
    says = EINVAL;
    cn(CLOCK_MONOTONIC, 0, 1, 0);
    ns(1, 0);
    clear(); show((int)sleep(4));
    says = ENOTSUP;
    cn(CLOCK_REALTIME, TIMER_ABSTIME, 1, 0);
    ns(1, 0);
    return 0;
}
