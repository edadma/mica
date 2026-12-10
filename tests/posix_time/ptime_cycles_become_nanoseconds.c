// clock_gettime over a program's own _clock and _time (docs/abi.md § Stubs): CLOCK_MONOTONIC and
// CLOCK_PROCESS_CPUTIME_ID are the cycles over 300,000 a second, the nanoseconds rounded down and
// exact for any 64-bit count — below, at and past 2^32, near 2^63 and at 2^64 - 2, the largest a
// stub answers that is not its failure; all ones is the failure, -1 with EINVAL, the timespec
// untouched. CLOCK_REALTIME is _time's seconds whatever they are, before 1970 and the largest
// time_t, but -1, the stub's failure. clock_getres and timespec_get fail where their stub does.
#include <errno.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "clock_prelude.h"
static unsigned long long cycles;
static long long seconds;
unsigned long long _clock(void) { return cycles; }
long long _time(void) { return seconds; }
static void mono(unsigned long long c) {
    struct timespec t = ts(5, 6), u = ts(5, 6);
    cycles = c; errno = 0;
    pd(clock_gettime(CLOCK_MONOTONIC, &t)); pts(&t); pd(clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &u)); pd(el(&t, &u) == 0); pd(errno == EINVAL); eol();
}
static void real(long long s) {
    struct timespec t = ts(5, 6);
    seconds = s; errno = 0;
    pd(clock_gettime(CLOCK_REALTIME, &t)); pts(&t); pd(errno == EINVAL); eol();
}
int main(void) {
    struct timespec t;
    mono(0); mono(1); mono(2); mono(3); mono(299999); mono(300000); mono(300001);
    mono(4294967295ULL); mono(4294967296ULL); mono(4294967297ULL);
    mono(9223372036854775807ULL); mono(9223372036854775808ULL); mono(9223372036854775807ULL + 1500002ULL);
    mono(18446744073709551614ULL); mono(18446744073709551615ULL);
    real(0); real(1700000000); real(-2); real(-2208988800LL); real(9223372036854775807LL); real(-9223372036854775807LL - 1); real(-1);
    seconds = -1; cycles = ~0ULL;
    t = ts(9, 9); errno = 0; pd(clock_getres(CLOCK_REALTIME, &t)); pd(errno == EINVAL); pts(&t); eol();
    t = ts(9, 9); errno = 0; pd(clock_getres(CLOCK_MONOTONIC, &t)); pd(errno == EINVAL); pts(&t); eol();
    t = ts(9, 9); errno = 0; pd(clock_getres(CLOCK_PROCESS_CPUTIME_ID, &t)); pd(errno == EINVAL); pts(&t); eol();
    t = ts(9, 9); pd(timespec_get(&t, TIME_UTC)); pts(&t); eol();
    seconds = 0; cycles = 0;
    t = ts(9, 9); pd(clock_getres(CLOCK_REALTIME, &t)); pts(&t); pd(clock_getres(CLOCK_MONOTONIC, &t)); pts(&t); eol();
    t = ts(9, 9); pd(timespec_get(&t, TIME_UTC)); pts(&t); eol();
    return 0;
}
