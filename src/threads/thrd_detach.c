/* thrd_detach: would detach thread thr (C11 §7.26.5.3). The one thread there is is the caller, which
   C does not let a thread detach while it is joinable by another, and there is no other to join it:
   any thr answers thrd_error, nothing changed. */
#include <threads.h>

int thrd_detach(thrd_t thr)
{
    (void)thr;
    return thrd_error;
}
