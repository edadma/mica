// Cancellation, deferred. pthread_cancel of an id that is no thread's is ESRCH and leaves no
// request: pthread_testcancel returns. pthread_setcancelstate and pthread_setcanceltype store the old
// value where asked, take a null pointer for it, and refuse a value that is none with EINVAL, nothing
// changed or stored. A thread starts enabled and deferred. Cancelling itself answers 0 and returns;
// while cancellation is disabled pthread_testcancel returns and the request stays; enabling it does
// not act on a deferred request; the next pthread_testcancel does: the cleanup handlers run, then
// the functions atexit registered, and the program ends with status 0. errno is left alone.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
static void h(void *arg) { ps("h "); ps(arg); eol(); }
static void bye(void) { ps("atexit"); eol(); }
int main(void) {
    int s = 9, t = 9;

    atexit(bye); errno = 0;
    en(pthread_cancel(2)); en(pthread_cancel(PTHREAD_NULL)); pthread_testcancel(); ps("no request"); eol();
    en(pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, &s)); pd(s); en(pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, &t));
    pd(t); en(pthread_setcancelstate(2, &s)); en(pthread_setcancelstate(-1, &s)); en(pthread_setcanceltype(2, &t));
    en(pthread_setcanceltype(-1, &t)); pd(s); pd(t); eol();
    en(pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &s)); pd(s); en(pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL));
    en(pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &s)); pd(s); eol();
    en(pthread_cancel(pthread_self())); pthread_testcancel(); ps("disabled"); eol();
    en(pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL)); en(pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, &s)); pd(s);
    ps("pending "); pd(errno); eol();
    pthread_cleanup_push(h, "cleanup");
    pthread_testcancel();
    ps("not reached"); eol();
    pthread_cleanup_pop(0);
    return 3;
}
