// The one thread is 1, to pthread_self as to pthread_kill and thrd_current, and pthread_equal tells
// ids apart. pthread_create starts none: EAGAIN, the id untouched and the routine never called, with
// attributes or without. pthread_join is EDEADLK for the thread itself, the value untouched, and
// ESRCH for any other id, PTHREAD_NULL among them; pthread_detach is 0 for the thread, as often as
// asked, and ESRCH for another. errno is left alone.
#include <pthread.h>
#include <signal.h>
#include <threads.h>
#include "test.h"
#include "pthread_prelude.h"
static void *start(void *arg) { ps("started "); return arg; }
int main(void) {
    pthread_t t = 77, self;
    pthread_attr_t a;
    void *v = &t;

    errno = 0;
    self = pthread_self(); pu(self); pd(pthread_equal(self, pthread_self()) != 0); pd(pthread_equal(self, 2));
    pd(pthread_equal(self, PTHREAD_NULL)); pd(pthread_equal(5, 5) != 0); eol();
    en(pthread_create(&t, NULL, start, NULL)); pu(t);
    pthread_attr_init(&a); en(pthread_create(&t, &a, start, &t)); pu(t); eol();
    en(pthread_join(self, &v)); pd(v == &t); en(pthread_join(2, &v)); en(pthread_join(PTHREAD_NULL, NULL));
    en(pthread_join(t, NULL)); pd(v == &t); eol();
    en(pthread_detach(self)); en(pthread_detach(self)); en(pthread_detach(2)); en(pthread_detach(PTHREAD_NULL));
    en(pthread_join(self, NULL)); eol();
    en(pthread_kill(pthread_self(), 0)); pu(thrd_current()); pd(errno); eol();
    return 0;
}
