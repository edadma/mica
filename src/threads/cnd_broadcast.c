/* cnd_broadcast: unblocks every thread waiting on *cond (C11 §7.26.3.1). The caller is the only
   thread, so none is waiting: it does nothing and answers thrd_success, as C asks where none waits. */
#include <threads.h>

int cnd_broadcast(cnd_t *cond)
{
    (void)cond;
    return thrd_success;
}
