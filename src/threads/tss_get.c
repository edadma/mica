/* tss_get: key's value for the calling thread (C11 §7.26.6.3), null where tss_set has not given it one
   since tss_create made it. A key that does not exist answers null too. */
#include "__tss.h"

void *tss_get(tss_t key)
{
    return key < __YALIBC_TSS_KEYS ? __yalibc_tss.values[key] : 0;
}
