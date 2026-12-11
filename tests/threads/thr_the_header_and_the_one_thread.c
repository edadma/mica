// threads.h alone: it includes time.h (struct timespec, TIME_UTC), thread_local is spelled
// _Thread_local, TSS_DTOR_ITERATIONS is 4, ONCE_FLAG_INIT initializes a once_flag alone and in an
// array, and the enumeration constants are yalibc's distinct values (thrd_success 0, busy 1, error 2,
// nomem 3, timedout 4; mtx_plain 0, recursive 1, timed 2). The functions on the one thread:
// thrd_create answers thrd_error, *thr untouched, its function never called; thrd_current answers the
// same id each time, 1, thrd_equal says it equals itself (1) and no other id (0); thrd_detach and
// thrd_join answer thrd_error for it and for any other id, *res untouched; thrd_yield returns.
#include <threads.h>
#include "test.h"
#define STR(x) #x
#define SPELL(x) STR(x)
static void eol(void) { putchar('.'); nl(); }
static int started;
static int start(void *arg) { started = *(int *)arg; return 5; }
static once_flag one = ONCE_FLAG_INIT;
static once_flag some[2] = { ONCE_FLAG_INIT, ONCE_FLAG_INIT };
int main(void) {
    struct timespec t;
    thrd_t thr = 77, me;
    int arg = 9, res = 66;
    ps(SPELL(thread_local)); nl();
    t.tv_nsec = 3;
    pd(TSS_DTOR_ITERATIONS); pd(TIME_UTC); pd((int)t.tv_nsec); pd(one.__done); pd(some[1].__done); eol();
    pd(thrd_success); pd(thrd_busy); pd(thrd_error); pd(thrd_nomem); pd(thrd_timedout); eol();
    pd(mtx_plain); pd(mtx_recursive); pd(mtx_timed); eol();
    pd(thrd_create(&thr, start, &arg)); pu(thr); pd(started); eol();
    me = thrd_current();
    pu(me); pd(thrd_current() == me); pd(thrd_equal(me, thrd_current())); pd(thrd_equal(me, (thrd_t)(me + 1))); pd(thrd_equal(0, 0)); eol();
    pd(thrd_detach(me)); pd(thrd_detach((thrd_t)(me + 1))); pd(thrd_join(me, &res)); pd(thrd_join((thrd_t)(me + 1), &res)); pd(thrd_join(me, NULL)); pd(res); eol();
    thrd_yield();
    ps("yielded"); nl();
    return 0;
}
