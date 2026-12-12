// pthread_once calls the routine the first time a control is used and never again through it,
// whatever routine comes later; each control has its own first time; a call with the same control
// from within the routine calls nothing. pthread_cleanup_push and pthread_cleanup_pop are a pair in
// one block: the pop takes the innermost handler off and calls it with its argument when its own
// argument is not 0, pairs nest and repeat in a loop, and the push evaluates its arguments once.
// errno is left alone.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
static pthread_once_t once = PTHREAD_ONCE_INIT, other = PTHREAD_ONCE_INIT, nest = PTHREAD_ONCE_INIT;
static int calls;
static void init(void) { calls++; ps("init "); }
static void again(void) { ps("again "); en(pthread_once(&nest, again)); }
static void h(void *arg) { ps("h"); ps(arg); putchar(' '); }
int main(void) {
    int i, n = 0;

    errno = 0;
    en(pthread_once(&once, init)); en(pthread_once(&once, init)); en(pthread_once(&once, again)); pd(calls);
    en(pthread_once(&other, init)); pd(calls); eol();
    en(pthread_once(&nest, again)); en(pthread_once(&nest, again)); eol();

    pthread_cleanup_push(h, "a");
    pthread_cleanup_push(h, "b");
    ps("in ");
    pthread_cleanup_pop(1);
    ps("mid ");
    pthread_cleanup_pop(0);
    eol();

    for (i = 0; i < 3; i++) {
        pthread_cleanup_push(h, "c");
        pd(i);
        pthread_cleanup_pop(i & 1);
    }
    eol();

    pthread_cleanup_push(h, (n++, "d"));
    pthread_cleanup_push(h, "e");
    pthread_cleanup_pop(-5);
    pthread_cleanup_pop(n);
    pd(n); pd(errno); eol();
    return 0;
}
