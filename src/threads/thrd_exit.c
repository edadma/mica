/* thrd_exit: ends the calling thread with result code res (C17 §7.26.5.5). First each key of
   thread-specific storage with a destructor and a non-null value has its value made null and its
   destructor called with the old one, in rounds while values are left, TSS_DTOR_ITERATIONS rounds at
   most. The thread is the program's last, so the program then ends as exit(EXIT_SUCCESS) would end it
   (§7.26.5.5p4): whatever res is, the status is EXIT_SUCCESS's, the functions atexit registered are
   called and the streams flushed. __yalibc_tss_hook is null until tss_create makes a key, so a program
   that makes none links no table of storage. exit and a return from main run no destructor. */
#include <stdlib.h>
#include <threads.h>

void (*__yalibc_tss_hook)(void);

_Noreturn void thrd_exit(int res)
{
    (void)res;
    if (__yalibc_tss_hook)
        __yalibc_tss_hook();
    exit(EXIT_SUCCESS);
}
