/* cnd_wait: would unlock *mtx and wait until *cond is signalled (C11 §7.26.3.6). Only another thread
   could signal it and there is none, so the wait would never end: it answers thrd_error at once, *mtx
   still locked as it was. */
#include <threads.h>

int cnd_wait(cnd_t *cond, mtx_t *mtx)
{
    (void)cond;
    (void)mtx;
    return thrd_error;
}
