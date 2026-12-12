/* aio_cancel: cancels the operation of *aiocbp, or with a null aiocbp every operation on fildes
   (POSIX.1-2024). Every operation has ended by the time it could be cancelled: it answers
   AIO_ALLDONE, or -1 with errno EBADF for a fildes that is not open (fstat's answer). */
#include <aio.h>
#include <sys/stat.h>

int aio_cancel(int fildes, struct aiocb *aiocbp)
{
    struct stat st;

    (void)aiocbp;
    return fstat(fildes, &st) == -1 ? -1 : AIO_ALLDONE;
}
