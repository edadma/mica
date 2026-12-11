/* tss_set: makes val key's value for the calling thread (C11 §7.26.6.4), answering thrd_success, or
   thrd_error, nothing changed, where key does not exist (deleted, never made, or not a key at all). */
#include "__tss.h"

int tss_set(tss_t key, void *val)
{
    if (key >= __MICA_TSS_KEYS || !(__mica_tss.used >> key & 1))
        return thrd_error;
    __mica_tss.values[key] = val;
    return thrd_success;
}
