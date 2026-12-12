/* pthread_setcancelstate: sets the thread's cancelability state to state, PTHREAD_CANCEL_ENABLE or
   PTHREAD_CANCEL_DISABLE, and stores the one it had in *oldstate where oldstate is not null
   (POSIX.1-2024). Any other state answers EINVAL, nothing changed or stored. Enabling cancellation
   while a request is pending and the type is PTHREAD_CANCEL_ASYNCHRONOUS acts on the request before
   returning. */
#include <errno.h>
#include "__pthread.h"

int pthread_setcancelstate(int state, int *oldstate)
{
    if (state != PTHREAD_CANCEL_ENABLE && state != PTHREAD_CANCEL_DISABLE)
        return EINVAL;
    if (oldstate)
        *oldstate = __yalibc_pthread_cancel.state;
    __yalibc_pthread_cancel.state = (unsigned char)state;
    if (__yalibc_pthread_cancel.type == PTHREAD_CANCEL_ASYNCHRONOUS)
        pthread_testcancel();
    return 0;
}
