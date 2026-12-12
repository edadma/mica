/* pthread_setcanceltype: sets the thread's cancelability type to type, PTHREAD_CANCEL_DEFERRED or
   PTHREAD_CANCEL_ASYNCHRONOUS, and stores the one it had in *oldtype where oldtype is not null
   (POSIX.1-2024). Any other type answers EINVAL, nothing changed or stored. Making the type
   asynchronous while a request is pending and cancellation enabled acts on the request before
   returning. */
#include <errno.h>
#include "__pthread.h"

int pthread_setcanceltype(int type, int *oldtype)
{
    if (type != PTHREAD_CANCEL_DEFERRED && type != PTHREAD_CANCEL_ASYNCHRONOUS)
        return EINVAL;
    if (oldtype)
        *oldtype = __yalibc_pthread_cancel.type;
    __yalibc_pthread_cancel.type = (unsigned char)type;
    if (type == PTHREAD_CANCEL_ASYNCHRONOUS)
        pthread_testcancel();
    return 0;
}
