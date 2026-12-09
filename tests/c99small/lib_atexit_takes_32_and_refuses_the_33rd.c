// Thirty-two registrations succeed, as C99 asks at least; the 33rd is refused with a nonzero answer and
// not called, and the 32 are.
#include "test.h"
static int n;
static void count(void) { n++; }
static void report(void) { printf("%d", n); }
int main(void) {
    int i, r = 0;
    r |= atexit(report);
    for (i = 0; i < 31; i++) r |= atexit(count);
    pd(r); pd(atexit(count) != 0); pd(atexit(report) != 0);
    return 0;
}
