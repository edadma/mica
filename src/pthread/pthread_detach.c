/* pthread_detach: marks the thread thread as one whose storage is reclaimed when it ends
   (POSIX.1-2024). The one thread ends with the program, so there is nothing to mark and the answer
   is 0; any other id is no thread's, ESRCH. */
#include <errno.h>
#include "__pthread.h"

int pthread_detach(pthread_t thread)
{
    return thread == __YALIBC_THREAD ? 0 : ESRCH;
}
