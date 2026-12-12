// pthread_exit in a program with no key, no storage and no cleanup handler: the functions atexit
// registered run, the output is flushed and the status is 0, not the value given.
#include <pthread.h>
#include "test.h"
#include "pthread_prelude.h"
static void bye(void) { ps("atexit"); eol(); }
int main(void) {
    atexit(bye);
    ps("exiting"); eol();
    pthread_exit((void *)5);
}
