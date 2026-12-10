// CLOCK_MONOTONIC never goes back: 300 readings each later than the last (a reading takes cycles),
// each a valid timespec. CLOCK_PROCESS_CPUTIME_ID is the same count, read between two monotonic
// readings within them; CLOCK_REALTIME, with the emulator's time fixed at the .time, is that time
// plus the whole seconds the count makes, so a monotonic reading's seconds lie between two calendar
// readings' around it, here after a loop of 40,000 rounds, more than a second.
#include "test.h"
#include "tm_prelude.h"
#include "fd_prelude.h"
#include "clock_prelude.h"
int main(void) {
    struct timespec a, b, c, r1, r2;
    int i, back = 0, bad = 0;
    volatile long n;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (i = 0; i < 300; i++) {
        clock_gettime(CLOCK_MONOTONIC, &b);
        if (b.tv_nsec < 0 || b.tv_nsec >= 1000000000L) bad++;
        if (!later(&a, &b) || el(&a, &b) == 0) back++;
        a = b;
    }
    pd(back); pd(bad); eol();
    clock_gettime(CLOCK_MONOTONIC, &a); clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &c); clock_gettime(CLOCK_MONOTONIC, &b);
    pd(later(&a, &c)); pd(later(&c, &b)); pd(el(&a, &c) > 0); pd(el(&c, &b) > 0); eol();
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (n = 0; n < 40000; n++)
        ;
    clock_gettime(CLOCK_REALTIME, &r1); clock_gettime(CLOCK_MONOTONIC, &b); clock_gettime(CLOCK_REALTIME, &r2);
    pd(el(&a, &b) > 1000000000LL); pd(r1.tv_sec - 1700000000 <= b.tv_sec); pd(b.tv_sec <= r2.tv_sec - 1700000000);
    pd(r1.tv_sec >= 1700000001); pd(r1.tv_nsec); pd(r2.tv_nsec); eol();
    return 0;
}
