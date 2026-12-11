// thrd_sleep waits at least the duration, as CLOCK_MONOTONIC measures it, and answers 0, *remaining
// untouched (nothing interrupts it, so -1 is never answered); past it, it overshoots by less than 4
// readings g measured back to back, as nanosleep does. 0 s 0 ns returns at once; a null remaining
// is taken. tv_nsec 1000000000 or -1, or a negative tv_sec, answers -2 (a negative value other than
// -1) at once, *remaining untouched. errno is left alone throughout.
#include <errno.h>
#include <threads.h>
#include "test.h"
#include "tm_prelude.h"
#include "clock_prelude.h"
static void eol(void) { putchar('.'); nl(); }
static long long g;
static void nap(long long s, long ns) {
    struct timespec q = ts(s, ns), rem = ts(77, 77), a, b;
    long long e, want = s * 1000000000LL + ns;
    int r;
    clock_gettime(CLOCK_MONOTONIC, &a); r = thrd_sleep(&q, &rem); clock_gettime(CLOCK_MONOTONIC, &b);
    e = el(&a, &b);
    pd(r); pts(&rem);
    if (r == 0) { pd(e >= want); pd(e - want < 4 * g); } else pd(e < 4 * g);
    eol();
}
int main(void) {
    struct timespec a, b, q = ts(0, 1000);
    errno = 0;
    clock_gettime(CLOCK_MONOTONIC, &a); clock_gettime(CLOCK_MONOTONIC, &b); g = el(&a, &b);
    nap(0, 1000000);
    nap(0, 0);
    nap(0, 999999999);
    nap(0, 1000000000);
    nap(0, -1);
    nap(-1, 0);
    pd(thrd_sleep(&q, NULL)); pd(errno); eol();
    return 0;
}
