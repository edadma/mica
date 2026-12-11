/* call_once: calls func, with no arguments, the first time it is called with flag, and never again
   through that flag (C11 §7.26.2.1). The flag is marked before func is called, so a call of call_once
   with the same flag from within func, or after func has left by longjmp or ended the program, calls
   nothing. */
#include <threads.h>

void call_once(once_flag *flag, void (*func)(void))
{
    if (!flag->__done) {
        flag->__done = 1;
        func();
    }
}
