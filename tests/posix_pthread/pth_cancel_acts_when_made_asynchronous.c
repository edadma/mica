// A deferred cancellation request stays pending through pthread_cancel and through a
// pthread_setcanceltype that leaves the type deferred. Making the type asynchronous acts on it at
// once: pthread_setcanceltype does not return, the cleanup handler runs, and the program ends with
// status 0.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
static void h(void *arg) { ps("h "); ps(arg); eol(); }
static void bye(void) { ps("atexit"); eol(); }
int main(void) {
    int t = 9;

    atexit(bye);
    en(pthread_cancel(pthread_self())); en(pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, &t)); pd(t); ps("held"); eol();
    pthread_cleanup_push(h, "cleanup");
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, &t);
    ps("not reached"); eol();
    pthread_cleanup_pop(0);
    return 3;
}
