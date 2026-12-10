// nanosleep waits at least the interval, as CLOCK_MONOTONIC measures it, and answers 0, *rmtp
// untouched (nothing interrupts it). Past the interval it overshoots by its own work, under 4
// readings g measured back to back: what follows a reading's call of _clock in the one before it,
// its own reading to start from, the deadline turned into a cycle count, and one call of _clock past
// it (on Bitty8 a reading is some 17 ms of 64-bit division, so a 1 ms sleep takes about 50). 0 s
// 0 ns returns at once, within the same. tv_nsec 999999999 is valid; 1000000000 and -1, and a negative tv_sec, are -1 with EINVAL,
// at once, *rmtp untouched.
#include <errno.h>
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "clock_prelude.h"
static long long g;
static void nap(long long s, long ns) {
    struct timespec q = ts(s, ns), rem = ts(77, 77), a, b;
    long long e, want = s * 1000000000LL + ns;
    int r;
    errno = 0;
    clock_gettime(CLOCK_MONOTONIC, &a); r = nanosleep(&q, &rem); clock_gettime(CLOCK_MONOTONIC, &b);
    e = el(&a, &b);
    pd(r); pd(errno == EINVAL); pts(&rem);
    if (r == 0) { pd(e >= want); pd(e - want < 4 * g); } else pd(e < 4 * g);
    eol();
}
int main(void) {
    struct timespec a, b, q = ts(0, 1000);
    clock_gettime(CLOCK_MONOTONIC, &a); clock_gettime(CLOCK_MONOTONIC, &b); g = el(&a, &b);
    nap(0, 1000000);
    nap(0, 0);
    nap(0, 1);
    nap(0, 999999999);
    nap(1, 0);
    nap(0, 1000000000);
    nap(0, -1);
    nap(-1, 0);
    nap(-1, 999999999);
    pd(nanosleep(&q, NULL)); eol();
    return 0;
}
