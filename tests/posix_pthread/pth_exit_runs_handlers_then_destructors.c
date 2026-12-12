// pthread_exit: the cleanup handlers still pushed run first, innermost first, with cancellation
// disabled and the keys' values still there; then the destructors of thread-specific data, each key
// with a destructor and a value, lowest first, its value null by the time the destructor runs, and
// again in a second round for a value a destructor set meanwhile; a key with no destructor, or no
// value, calls nothing. Then the destructors of C's thread-specific storage, then the functions
// atexit registered, and the program ends with status 0 whatever pthread_exit was given, its output
// flushed.
#include <pthread.h>
#include <threads.h>
#include "test.h"
#include "pthread_prelude.h"
static pthread_key_t k1, k2, k3, k4;
static tss_t t1;
static void h(void *arg) {
    int s = 9;
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &s);
    ps("h "); ps(arg); putchar(' '); pd(pthread_getspecific(k1) != NULL); pd(s); eol();
}
static void d1(void *v) { ps("d1 "); ps(v); putchar(' '); pd(pthread_getspecific(k1) == NULL); eol(); }
static void d2(void *v) { ps("d2 "); ps(v); eol(); pthread_setspecific(k1, "back"); }
static void td(void *v) { ps("tss "); ps(v); eol(); }
static void bye(void) { ps("atexit"); eol(); }
int main(void) {
    atexit(bye);
    pthread_key_create(&k1, d1); pthread_key_create(&k2, d2); pthread_key_create(&k3, NULL); pthread_key_create(&k4, d2);
    pthread_setspecific(k1, "one"); pthread_setspecific(k2, "two"); pthread_setspecific(k3, "three");
    tss_create(&t1, td); tss_set(t1, "c11");
    pthread_cleanup_push(h, "outer");
    pthread_cleanup_push(h, "inner");
    ps("exiting"); eol();
    pthread_exit(&k1);
    pthread_cleanup_pop(0);
    pthread_cleanup_pop(0);
    ps("not reached"); eol();
    return 3;
}
