/* POSIX.1-2024's aio.h (README.md § Memory, IPC and asynchronous I/O): asynchronous input and
   output with one thread and no system to queue a request to. aio_read, aio_write and aio_fsync do
   the operation before they return and keep its result in the control block, which aio_error and
   aio_return read; so no operation is ever in progress: aio_suspend returns at once and aio_cancel
   answers AIO_ALLDONE. A request asking for a signal has it sent when the operation is done, before
   the function returns; one asking for a thread is refused with EAGAIN. signal.h and time.h come
   with it for struct sigevent and struct timespec, and fcntl.h for aio_fsync's O_SYNC and O_DSYNC,
   as POSIX allows. */
#ifndef _AIO_H
#define _AIO_H

#include <sys/types.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>

/* An asynchronous operation's control block: the file, the offset in it, the buffer and its length,
   the priority offset (not used: _POSIX_PRIORITIZED_IO is 0), how its end is told, and what
   lio_listio does with it. The last two members are the library's: the operation's error number and
   what it returned. */
struct aiocb {
    int aio_fildes;
    off_t aio_offset;
    volatile void *aio_buf;
    size_t aio_nbytes;
    int aio_reqprio;
    struct sigevent aio_sigevent;
    int aio_lio_opcode;
    int __yalibc_error;
    ssize_t __yalibc_result;
};

/* What aio_cancel answers. */
#define AIO_CANCELED 0
#define AIO_NOTCANCELED 1
#define AIO_ALLDONE 2

/* What lio_listio does with a control block, and whether it waits. */
#define LIO_READ 0
#define LIO_WRITE 1
#define LIO_NOP 2
#define LIO_WAIT 0
#define LIO_NOWAIT 1

int aio_cancel(int fildes, struct aiocb *aiocbp);
int aio_error(const struct aiocb *aiocbp);
int aio_fsync(int op, struct aiocb *aiocbp);
int aio_read(struct aiocb *aiocbp);
ssize_t aio_return(struct aiocb *aiocbp);
int aio_suspend(const struct aiocb *const list[], int nent, const struct timespec *timeout);
int aio_write(struct aiocb *aiocbp);
int lio_listio(int mode, struct aiocb *restrict const list[restrict], int nent, struct sigevent *restrict sig);

#endif
