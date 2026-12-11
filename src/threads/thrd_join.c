/* thrd_join: would wait for thread thr to end and store its result in *res (C11 §7.26.5.6). The one
   thread there is is the caller, which would wait for itself for ever: any thr answers thrd_error at
   once, *res untouched. */
#include <threads.h>

int thrd_join(thrd_t thr, int *res)
{
    (void)thr;
    (void)res;
    return thrd_error;
}
