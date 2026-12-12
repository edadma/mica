/* pthread_testcancel: a cancellation point (POSIX.1-2024). With a cancellation request pending and
   cancellation enabled the thread ends as pthread_exit(PTHREAD_CANCELED) ends it; otherwise nothing
   happens, a request made while cancellation is disabled staying pending. */
#include "__pthread.h"

void pthread_testcancel(void)
{
    if (__yalibc_pthread_cancel.pending && __yalibc_pthread_cancel.state == PTHREAD_CANCEL_ENABLE)
        pthread_exit(PTHREAD_CANCELED);
}
