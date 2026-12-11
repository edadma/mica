/* quick_exit: calls the functions at_quick_exit registered, the last first, then ends the program with
   status as _Exit does (C11 §7.22.4.7): no function atexit registered is called, and no stream is
   flushed or closed, so whatever waits in a buffer is lost. __yalibc_quick_exit_hook is null until
   at_quick_exit registers one. */
#include <stdlib.h>

void (*__yalibc_quick_exit_hook)(void);

_Noreturn void quick_exit(int status)
{
    if (__yalibc_quick_exit_hook)
        __yalibc_quick_exit_hook();
    _Exit(status);
}
