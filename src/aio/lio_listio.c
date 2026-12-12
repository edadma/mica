/* lio_listio: starts the nent operations of list — aio_read for a control block whose aio_lio_opcode
   is LIO_READ, aio_write for LIO_WRITE; a null pointer and LIO_NOP are passed over (POSIX.1-2024).
   Each is done in turn, as aio_read and aio_write do it, its own end told as its aio_sigevent asks
   and its statuses left for aio_error and aio_return; so LIO_WAIT and LIO_NOWAIT differ only in
   what follows: with LIO_NOWAIT the end of them all is told as *sig asks, unless sig is null, and
   with LIO_WAIT sig is not read. It answers 0, or -1 with errno: EINVAL for a mode that is neither,
   an nent below 0 or above AIO_LISTIO_MAX, and a *sig of LIO_NOWAIT that is no notification, and
   EAGAIN for one asking for a thread, each before anything is done; then EAGAIN where an operation
   was refused by its function (its aio_sigevent) — the others are done all the same — and
   otherwise EIO where one failed, whose error aio_error tells: its function's, or EINVAL, with a
   return status of -1, for an aio_lio_opcode that is none of the three. */
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include "__aio.h"

int lio_listio(int mode, struct aiocb *restrict const list[restrict], int nent, struct sigevent *restrict sig)
{
    int saved = errno, i, e = 0;

    if ((mode != LIO_WAIT && mode != LIO_NOWAIT) || nent < 0 || nent > AIO_LISTIO_MAX)
        e = EINVAL;
    else if (mode == LIO_NOWAIT && sig != NULL)
        e = __yalibc_aio_check(sig);
    if (e != 0) {
        errno = e;
        return -1;
    }
    for (i = 0; i < nent; i++) {
        struct aiocb *cb = list[i];
        int r;

        if (cb == NULL || cb->aio_lio_opcode == LIO_NOP)
            continue;
        if (cb->aio_lio_opcode == LIO_READ)
            r = aio_read(cb);
        else if (cb->aio_lio_opcode == LIO_WRITE)
            r = aio_write(cb);
        else {
            cb->__yalibc_error = EINVAL;
            cb->__yalibc_result = -1;
            r = 0;
        }
        if (r == -1)
            e = EAGAIN;
        else if (cb->__yalibc_error != 0 && e == 0)
            e = EIO;
    }
    if (mode == LIO_NOWAIT && sig != NULL)
        __yalibc_aio_notify(sig);
    errno = saved;
    if (e != 0) {
        errno = e;
        return -1;
    }
    return 0;
}
