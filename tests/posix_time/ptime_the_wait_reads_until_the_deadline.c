// The core's wait, under clock_nanosleep, over a program's own _clock and _time, each answering a
// count that steps on with every call (docs/abi.md § Stubs). On CLOCK_MONOTONIC the deadline becomes
// the first cycle count that reads it or later, s 300000 + ceil(ns 300000 / 1e9): 3333 ns is 1 cycle
// (3333 1/3 ns), 3334 ns 2, 999999999 ns 300000; a count already there returns at the first call; the
// largest deadline a count reaches, 2^64 - 2 cycles, is waited for; one past it, all ones being the
// stub's failure, waits until _clock fails, EINVAL, as a failure in the middle of a wait does. A
// relative wait starts from the clock's reading, rounded down to the nanosecond, carrying into the
// seconds. On CLOCK_REALTIME, in whole seconds, a deadline is read once _time answers its second
// with 0 ns, or the second after; -1 is _time's failure, even when it falls on the way to a later
// deadline. Each line: the answer, the last count read and the calls of the stub.
#include <unistd.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "clock_prelude.h"
static unsigned long long cycles, step, last;
static long long seconds, slast;
static int calls, fail_at;
unsigned long long _clock(void) { calls++; if (calls == fail_at) return last = ~0ULL; last = cycles; cycles += step; return last; }
long long _time(void) { calls++; if (calls == fail_at) return slast = -1; slast = seconds; seconds += step; return slast; }
static void mono(int flags, unsigned long long start, unsigned long long by, long long s, long ns) {
    struct timespec d = ts(s, ns);
    cycles = start; step = by; calls = 0;
    pd(clock_nanosleep(CLOCK_MONOTONIC, flags, &d, NULL)); pull(last); pd(calls); eol();
}
static void real(int flags, long long start, long long s, long ns) {
    struct timespec d = ts(s, ns);
    seconds = start; step = 1; calls = 0;
    pd(clock_nanosleep(CLOCK_REALTIME, flags, &d, NULL)); pll(slast); pd(calls); eol();
}
int main(void) {
    struct timespec d = ts(0, 3333);
    fail_at = 0;
    mono(TIMER_ABSTIME, 0, 1, 0, 0);
    mono(TIMER_ABSTIME, 0, 1, 0, 3333);
    mono(TIMER_ABSTIME, 0, 1, 0, 3334);
    mono(TIMER_ABSTIME, 299990, 1, 0, 999999999);
    mono(TIMER_ABSTIME, 299990, 1, 1, 0);
    mono(TIMER_ABSTIME, 299990, 1, 1, 1);
    mono(TIMER_ABSTIME, 500, 1, 0, 1);
    mono(TIMER_ABSTIME, 0, 7000, 0, 10000000);
    mono(TIMER_ABSTIME, 18446744073709199997ULL, 1, 61489146912364LL, 0);
    mono(TIMER_ABSTIME, 18446744073709551611ULL, 1, 61489146912365LL, 172046666);
    mono(TIMER_ABSTIME, 18446744073709551612ULL, 1, 61489146912365LL, 172046667);
    mono(TIMER_ABSTIME, 18446744073709551612ULL, 1, 61489146912365LL, 999999999);
    mono(TIMER_ABSTIME, 18446744073709551612ULL, 1, 61489146912366LL, 0);
    mono(TIMER_ABSTIME, 18446744073709551612ULL, 1, 9223372036854775807LL, 999999999);
    fail_at = 3;
    mono(TIMER_ABSTIME, 0, 1, 0, 100000000);
    mono(0, 0, 1, 0, 100000000);
    fail_at = 1;
    mono(0, 0, 1, 0, 1);
    fail_at = 0;
    mono(0, 0, 1, 0, 3333);
    mono(0, 1, 1, 0, 3333);
    mono(0, 299999, 1, 0, 3334);
    mono(0, 299999, 1, 0, 3333);
    mono(0, 300000, 100000, 2, 0);
    mono(0, 0, 100000, 0, 0);
    mono(2, 0, 1, 0, 3333);
    cycles = 299999; step = 1; calls = 0; pd(nanosleep(&d, NULL)); pull(last); pd(calls); eol();
    cycles = 0; step = 150000; calls = 0; pd(sleep(2)); pull(last); pd(calls); eol();
    real(TIMER_ABSTIME, 1700000000, 1700000000, 0);
    real(TIMER_ABSTIME, 1700000000, 1700000000, 1);
    real(TIMER_ABSTIME, 1700000000, 1700000003, 0);
    real(TIMER_ABSTIME, 1700000000, 1699999995, 500);
    real(TIMER_ABSTIME, -3, 0, 0);
    real(TIMER_ABSTIME, -1, 0, 0);
    real(0, 1700000000, 0, 1);
    real(0, 1700000000, 2, 0);
    real(0, 1700000000, 0, 0);
    real(0, -5, 1, 0);
    fail_at = 2;
    real(0, 1700000000, 5, 0);
    fail_at = 1;
    real(0, 1700000000, 5, 0);
    return 0;
}
