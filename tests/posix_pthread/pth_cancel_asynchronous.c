// Cancellation, asynchronous: with the type PTHREAD_CANCEL_ASYNCHRONOUS and cancellation enabled,
// pthread_cancel of the thread itself acts at once and does not return. The cleanup handler runs
// with cancellation disabled and deferred, so a pthread_testcancel within it returns; then the
// functions atexit registered run and the program ends with status 0.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
static void h(void *arg) {
    int s = 9, t = 9;
    pthread_testcancel();
    pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, &t); pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &s);
    ps("h "); ps(arg); putchar(' '); pd(s); pd(t); eol();
}
static void bye(void) { ps("atexit"); eol(); }
int main(void) {
    int t = 9;

    atexit(bye);
    en(pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, &t)); pd(t);
    en(pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, &t)); pd(t); ps("asynchronous"); eol();
    pthread_cleanup_push(h, "cleanup");
    pthread_cancel(pthread_self());
    ps("not reached"); eol();
    pthread_cleanup_pop(0);
    return 3;
}
