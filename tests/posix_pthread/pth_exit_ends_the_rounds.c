// A destructor that sets its key's value again each time it runs is called
// PTHREAD_DESTRUCTOR_ITERATIONS (4) times by pthread_exit and no more; the value it left is still
// there when the functions atexit registered run.
#include <pthread.h>
#include <limits.h>
#include "test.h"
#include "pthread_prelude.h"
static pthread_key_t k;
static int n;
static void d(void *v) { n++; pd(n); pthread_setspecific(k, v); }
static void bye(void) { pd(n); pd(pthread_getspecific(k) == &n); eol(); }
int main(void) {
    atexit(bye);
    pd(PTHREAD_DESTRUCTOR_ITERATIONS);
    pthread_key_create(&k, d); pthread_setspecific(k, &n);
    pthread_exit(NULL);
}
