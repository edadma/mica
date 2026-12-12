/* aio_return: the return status of the operation of *aiocbp (POSIX.1-2024): what its read or write
   answered — the bytes moved, or -1 — and 0 or -1 for aio_fsync's. */
#include <aio.h>

ssize_t aio_return(struct aiocb *aiocbp)
{
    return aiocbp->__yalibc_result;
}
