/* aio_error: the error status of the operation of *aiocbp (POSIX.1-2024): 0 for one that worked,
   else the error number its read, write or synchronizing gave. No operation is ever in progress, so
   it never answers EINPROGRESS, nor ECANCELED: none is cancelled. */
#include <aio.h>

int aio_error(const struct aiocb *aiocbp)
{
    return aiocbp->__yalibc_error;
}
