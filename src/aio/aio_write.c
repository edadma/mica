/* aio_write: writes the aio_nbytes bytes at aio_buf to the file aio_fildes at aio_offset
   (POSIX.1-2024). With no system to queue the request to, the write is done before aio_write
   returns, as pwrite does it, the file's own offset unmoved; what pwrite answered is aio_return's
   and its error number aio_error's (0 for a write that worked), and aio_write answers 0 with errno
   as it was. Then the end is told as aio_sigevent asks: SIGEV_SIGNAL's signal is sent before
   aio_write returns. A request that cannot be told is not done: aio_write answers -1 with errno
   EAGAIN for SIGEV_THREAD, no thread being there to start, and EINVAL for a notification or a signal
   number that is none, the control block untouched. aio_reqprio and aio_lio_opcode are not read. */
#include <errno.h>
#include "__aio.h"

int aio_write(struct aiocb *aiocbp)
{
    int saved = errno, e = __yalibc_aio_check(&aiocbp->aio_sigevent);

    if (e != 0) {
        errno = e;
        return -1;
    }
    __yalibc_aio_done(aiocbp,
                      pwrite(aiocbp->aio_fildes, (const void *)aiocbp->aio_buf, aiocbp->aio_nbytes, aiocbp->aio_offset),
                      saved);
    return 0;
}
