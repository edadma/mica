/* pthread_setspecific: sets the thread's value for the key key of thread-specific data to value
   and answers 0 (POSIX.1-2024); EINVAL, nothing set, for a key that does not exist. */
#include <errno.h>
#include "__pthread.h"

int pthread_setspecific(pthread_key_t key, const void *value)
{
    if (key >= PTHREAD_KEYS_MAX || !(__yalibc_pthread_keys.used[key >> 3] >> (key & 7) & 1))
        return EINVAL;
    __yalibc_pthread_keys.values[key] = (void *)value;
    return 0;
}
