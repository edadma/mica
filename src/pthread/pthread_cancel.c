/* pthread_cancel: asks that the thread thread be cancelled (POSIX.1-2024). The one thread can only
   ask it of itself: the request is left pending and 0 answered, and it is acted on, as
   pthread_exit(PTHREAD_CANCELED), at the thread's next pthread_testcancel while cancellation is
   enabled — or here, before returning, when it is enabled and the type is
   PTHREAD_CANCEL_ASYNCHRONOUS. Any other id is no thread's, ESRCH. */
#include <errno.h>
#include "__pthread.h"

int pthread_cancel(pthread_t thread)
{
    if (thread != __YALIBC_THREAD)
        return ESRCH;
    __yalibc_pthread_cancel.pending = 1;
    if (__yalibc_pthread_cancel.type == PTHREAD_CANCEL_ASYNCHRONOUS)
        pthread_testcancel();
    return 0;
}
