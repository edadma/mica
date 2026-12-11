// thrd_exit ends the one thread, so the program, after the destructors of thread-specific storage:
// each key with a destructor and a non-null value, lowest first, has its value made null (tss_get in
// the destructor answers null) and its destructor called with the old value, in rounds while any was
// called, TSS_DTOR_ITERATIONS (4) rounds at most. A key with a value but no destructor, one with a
// destructor but a null value, and a deleted one are passed over. A value a destructor sets on a lower
// key is destroyed the next round; a destructor that sets its own value again is called in each of
// the 4 rounds and no more. Then the program ends as exit(EXIT_SUCCESS) would, whatever thrd_exit's
// argument (3): the atexit function runs after the destructors, stdout is flushed, and the status is
// 0. Nothing after the call runs.
#include <threads.h>
#include "test.h"
static char x[8];
static tss_t k[7];
static void eol(void) { putchar('.'); nl(); }
static void say(const char *s, void *p) { ps(s); pd((int16_t)((char *)p - x)); }
static void a(void *p) { say("A ", p); pp(tss_get(k[0]), x); eol(); }
static void b(void *p) { say("B ", p); eol(); }
static void c(void *p) { say("C ", p); eol(); tss_set(k[3], p); }
static void d(void *p) { say("D ", p); eol(); tss_set(k[2], &x[2]); }
static void f(void *p) { say("F ", p); eol(); }
static void bye(void) { ps("atexit"); nl(); }
int main(void) {
    static const tss_dtor_t dtors[7] = { a, NULL, b, c, d, NULL, f };
    int i;
    atexit(bye);
    for (i = 0; i < 7; i++) tss_create(&k[i], dtors[i]);
    tss_set(k[0], &x[0]); tss_set(k[1], &x[1]); tss_set(k[3], &x[3]); tss_set(k[4], &x[4]); tss_set(k[5], &x[5]);
    tss_set(k[6], &x[6]); tss_delete(k[6]);
    ps("before"); nl();
    thrd_exit(3);
    ps("after"); nl();
    return 1;
}
