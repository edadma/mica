/* __yalibc_aio_check, __yalibc_aio_notify, __yalibc_aio_done: how the end of an asynchronous
   operation is recorded and told (__aio.h). The signal of a SIGEV_SIGNAL is sent as the process's
   own: delivered at once with si_code SI_ASYNCIO and the value where it is not blocked, and queued
   as sigqueue queues it (si_code SI_QUEUE, the value kept) where it is. */
#include <errno.h>
#include <signal.h>
#include <unistd.h>
#include "__aio.h"
#include "__signal.h"

int __yalibc_aio_check(const struct sigevent *sig)
{
    switch (sig->sigev_notify) {
    case SIGEV_NONE:
        return 0;
    case SIGEV_SIGNAL:
        return __YALIBC_IS_SIGNAL(sig->sigev_signo) ? 0 : EINVAL;
    case SIGEV_THREAD:
        return EAGAIN;
    }
    return EINVAL;
}

void __yalibc_aio_notify(const struct sigevent *sig)
{
    int e = errno;

    if (sig->sigev_notify == SIGEV_SIGNAL) {
        if (__yalibc_sig_mask & __YALIBC_SIGBIT(sig->sigev_signo))
            sigqueue(getpid(), sig->sigev_signo, sig->sigev_value);
        else
            __yalibc_sig_send(sig->sigev_signo, SI_ASYNCIO, sig->sigev_value);
    }
    errno = e;
}

void __yalibc_aio_done(struct aiocb *cb, ssize_t r, int saved)
{
    cb->__yalibc_error = r == -1 ? errno : 0;
    cb->__yalibc_result = r;
    errno = saved;
    __yalibc_aio_notify(&cb->aio_sigevent);
}
