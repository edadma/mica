/* cnd_destroy: releases what *cond holds (C11 §7.26.3.2): nothing, no thread ever waiting on it. */
#include <threads.h>

void cnd_destroy(cnd_t *cond)
{
    (void)cond;
}
