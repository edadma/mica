// An asynchronous cancellation request made while cancellation is disabled stays pending:
// pthread_cancel answers 0 and returns. Enabling cancellation acts on it at once:
// pthread_setcancelstate does not return, the cleanup handler runs, and the program ends with
// status 0.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
static void h(void *arg) { ps("h "); ps(arg); eol(); }
static void bye(void) { ps("atexit"); eol(); }
int main(void) {
    int s = 9;

    atexit(bye);
    en(pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL)); en(pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL));
    en(pthread_cancel(pthread_self())); en(pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &s)); pd(s); ps("held"); eol();
    pthread_cleanup_push(h, "cleanup");
    pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, &s);
    ps("not reached"); eol();
    pthread_cleanup_pop(0);
    return 3;
}
