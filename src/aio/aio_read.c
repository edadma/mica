/* aio_read: reads aio_nbytes bytes of the file aio_fildes at aio_offset into aio_buf (POSIX.1-2024).
   With no system to queue the request to, the read is done before aio_read returns, as pread does
   it, the file's own offset unmoved; what pread answered is aio_return's and its error number
   aio_error's (0 for a read that worked) — a bad descriptor's EBADF and a negative offset's EINVAL
   among them — and aio_read answers 0 with errno as it was. Then the end is told as aio_sigevent
   asks: SIGEV_SIGNAL's signal is sent before aio_read returns. A request that cannot be told is not
   done: aio_read answers -1 with errno EAGAIN for SIGEV_THREAD, no thread being there to start, and
   EINVAL for a notification or a signal number that is none, the control block untouched.
   aio_reqprio and aio_lio_opcode are not read. */
#include <errno.h>
#include "__aio.h"

int aio_read(struct aiocb *aiocbp)
{
    int saved = errno, e = __yalibc_aio_check(&aiocbp->aio_sigevent);

    if (e != 0) {
        errno = e;
        return -1;
    }
    __yalibc_aio_done(aiocbp, pread(aiocbp->aio_fildes, (void *)aiocbp->aio_buf, aiocbp->aio_nbytes, aiocbp->aio_offset),
                      saved);
    return 0;
}
