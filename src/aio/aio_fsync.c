/* aio_fsync: has what was written to the file aio_fildes reach its storage, as fsync (op O_SYNC) or
   fdatasync (O_DSYNC) would (POSIX.1-2024). A write here is the system's as soon as it returns, with
   nothing held back for either to push, so the operation is done at once: an open descriptor's
   error status is 0 and its return status 0, a descriptor that is not open has EBADF and -1 (fstat's
   answer), and aio_fsync answers 0 with errno as it was, the end told as aio_sigevent asks. It
   answers -1 with errno EINVAL for an op that is neither, EAGAIN for SIGEV_THREAD and EINVAL for a
   notification or a signal number that is none, the control block untouched. */
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include "__aio.h"

int aio_fsync(int op, struct aiocb *aiocbp)
{
    struct stat st;
    int saved = errno, e = op != O_SYNC && op != O_DSYNC ? EINVAL : __yalibc_aio_check(&aiocbp->aio_sigevent);

    if (e != 0) {
        errno = e;
        return -1;
    }
    __yalibc_aio_done(aiocbp, fstat(aiocbp->aio_fildes, &st), saved);
    return 0;
}
