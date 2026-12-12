/* pthread_join: waits for the thread thread to end (POSIX.1-2024). The one thread is the caller, and
   joining oneself is EDEADLK; any other id is no thread's, ESRCH. *value_ptr is untouched. */
#include <errno.h>
#include "__pthread.h"

int pthread_join(pthread_t thread, void **value_ptr)
{
    (void)value_ptr;
    return thread == __YALIBC_THREAD ? EDEADLK : ESRCH;
}
