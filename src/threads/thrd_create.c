/* thrd_create: would start a thread running func(arg) (C11 §7.26.5.1). yalibc runs the program's thread
   alone and cannot start another, so the request cannot be honoured: it answers thrd_error, *thr
   untouched and func never called (thrd_nomem is for a lack of memory, which is not the reason). */
#include <threads.h>

int thrd_create(thrd_t *thr, thrd_start_t func, void *arg)
{
    (void)thr;
    (void)func;
    (void)arg;
    return thrd_error;
}
