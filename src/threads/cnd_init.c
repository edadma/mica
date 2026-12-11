/* cnd_init: makes *cond a condition variable with no thread waiting on it (C11 §7.26.3.3), answering
   thrd_success. */
#include <threads.h>

int cnd_init(cnd_t *cond)
{
    *cond = 0;
    return thrd_success;
}
