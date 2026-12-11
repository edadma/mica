// Thread-specific storage without thrd_exit. tss_create makes 8 keys, yalibc's 0 to 7, each with a null
// value, and refuses a ninth with thrd_error, the key untouched; tss_set gives a key a value that
// tss_get answers, and a null one again. tss_delete drops a key, its destructor not called: tss_get
// then answers null and tss_set thrd_error, and the next tss_create makes the same key again, its
// value null. A number that is no key (8, 200) answers null and thrd_error, and tss_delete of it does
// nothing. The program then returns from main with values and destructors left: neither the return
// nor exit runs a destructor (only thrd_exit does), the atexit function alone printing.
#include <threads.h>
#include "test.h"
static void eol(void) { putchar('.'); nl(); }
static char x[8];
static void dtor(void *p) { ps("dtor "); pd((int16_t)((char *)p - x)); nl(); }
static void bye(void) { ps("atexit"); nl(); }
int main(void) {
    tss_t k[8], extra = 99;
    int i;
    atexit(bye);
    for (i = 0; i < 8; i++) { pd(tss_create(&k[i], dtor)); pu(k[i]); }
    eol();
    pd(tss_create(&extra, dtor)); pu(extra); eol();
    for (i = 0; i < 8; i++) { pp(tss_get(k[i]), x); pd(tss_set(k[i], &x[i])); }
    eol();
    for (i = 0; i < 8; i++) pp(tss_get(k[i]), x);
    eol();
    pd(tss_set(k[2], NULL)); pp(tss_get(k[2]), x); pd(tss_set(k[2], &x[2])); eol();
    tss_delete(k[3]);
    pp(tss_get(k[3]), x); pd(tss_set(k[3], &x[3])); pp(tss_get(k[3]), x); eol();
    pd(tss_create(&extra, NULL)); pu(extra); pp(tss_get(extra), x); pd(tss_set(extra, &x[3])); pp(tss_get(extra), x); eol();
    pp(tss_get(8), x); pp(tss_get(200), x); pd(tss_set(8, x)); pd(tss_set(200, x)); tss_delete(8); tss_delete(200);
    pp(tss_get(k[7]), x); eol();
    return 0;
}
