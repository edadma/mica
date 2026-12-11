// thrd_exit's rounds of destructors end with the first that calls none: a destructor that leaves its
// value null is called once, not TSS_DTOR_ITERATIONS times, and a key whose value is null has its
// destructor passed over, as does one that never had a value. The status is 0 though main would
// return 9 and thrd_exit was given 1.
#include <threads.h>
#include "test.h"
static int n;
static void count(void *p) { (void)p; n++; }
static void bye(void) { ps("calls "); pd(n); putchar('.'); nl(); }
int main(void) {
    tss_t a, b, c;
    static char x;
    atexit(bye);
    tss_create(&a, count); tss_create(&b, count); tss_create(&c, count);
    tss_set(a, &x); tss_set(b, &x); tss_set(b, NULL);
    thrd_exit(1);
    return 9;
}
