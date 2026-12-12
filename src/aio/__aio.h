/* What aio.h's functions share: the telling of an operation's end, and unistd.h's pread and pwrite,
   over which aio_read and aio_write do their work. */
#ifndef __YALIBC_AIO_H
#define __YALIBC_AIO_H

#include <aio.h>

ssize_t pread(int fildes, void *buf, size_t nbyte, off_t offset);
ssize_t pwrite(int fildes, const void *buf, size_t nbyte, off_t offset);

/* Whether an end can be told as *sig asks: 0, or the error number that refuses it — EAGAIN for
   SIGEV_THREAD, there being no thread to start, EINVAL for a notification that is none of the three
   or a SIGEV_SIGNAL whose number is no signal. */
int __yalibc_aio_check(const struct sigevent *sig);

/* Tells an end as *sig, which __yalibc_aio_check passed, asks: SIGEV_SIGNAL's signal sent with its
   value, nothing for SIGEV_NONE. errno is left as it was. */
void __yalibc_aio_notify(const struct sigevent *sig);

/* Ends the operation of *cb, whose function answered r with errno set where r is -1: keeps the
   error number (0 where r is not -1) and r for aio_error and aio_return, and tells the end as
   cb->aio_sigevent asks. errno is left as it was before the operation, saved. */
void __yalibc_aio_done(struct aiocb *cb, ssize_t r, int saved);

#endif
