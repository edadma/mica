/* pthread_exit: ends the calling thread (POSIX.1-2024). Cancellation is first disabled and made
   deferred, so that nothing the thread still runs is cancelled; then the cleanup handlers pushed and
   not popped are popped and called, innermost first; then the destructors of thread-specific data
   run, in rounds while values are left, PTHREAD_DESTRUCTOR_ITERATIONS rounds at most, and after
   them those of C's thread-specific storage (threads.h's tss_create), the thread being the same
   one. The thread is the program's last, so the program then ends as exit(0) would end it: whatever
   value_ptr is, the status is 0, the functions atexit registered are called and the streams flushed.
   __yalibc_pthread_key_hook is null until pthread_key_create makes a key, so a program that makes
   none links no table of keys. exit and a return from main run neither handler nor destructor. */
#include <stdlib.h>
#include "__pthread.h"
#include "__tss.h"

void (*__yalibc_pthread_key_hook)(void);

_Noreturn void pthread_exit(void *value_ptr)
{
    (void)value_ptr;
    __yalibc_pthread_cancel.state = PTHREAD_CANCEL_DISABLE;
    __yalibc_pthread_cancel.type = PTHREAD_CANCEL_DEFERRED;
    while (__yalibc_pthread_cleanups)
        __yalibc_pthread_cleanup_pop(1);
    if (__yalibc_pthread_key_hook)
        __yalibc_pthread_key_hook();
    if (__yalibc_tss_hook)
        __yalibc_tss_hook();
    exit(0);
}
