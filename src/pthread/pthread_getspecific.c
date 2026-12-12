/* pthread_getspecific: the value the thread has set for the key key of thread-specific data, null
   where it has set none (POSIX.1-2024). A key that does not exist, which POSIX leaves undefined,
   answers null. */
#include "__pthread.h"

void *pthread_getspecific(pthread_key_t key)
{
    return key < PTHREAD_KEYS_MAX ? __yalibc_pthread_keys.values[key] : 0;
}
