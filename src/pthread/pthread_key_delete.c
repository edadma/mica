/* pthread_key_delete: deletes the key key of thread-specific data (POSIX.1-2024): it exists no
   more, its value is null and its destructor is not called; pthread_key_create may make it again.
   Answers 0, or EINVAL for a key that does not exist. */
#include <errno.h>
#include "__pthread.h"

int pthread_key_delete(pthread_key_t key)
{
    if (key >= PTHREAD_KEYS_MAX || !(__yalibc_pthread_keys.used[key >> 3] >> (key & 7) & 1))
        return EINVAL;
    __yalibc_pthread_keys.used[key >> 3] &= (unsigned char)~(1u << (key & 7));
    __yalibc_pthread_keys.values[key] = 0;
    return 0;
}
