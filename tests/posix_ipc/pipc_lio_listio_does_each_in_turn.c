// lio_listio does the operations of its list in turn, each as aio_read or aio_write does it
// (POSIX.1-2024 lio_listio). f holds "0123456789" and a newline. A list of a write of "abc" at 4
// and a read of 4 at 3 answers 0, errno as it was (7), and the read sees what the write wrote,
// "3abc". More than AIO_LISTIO_MAX (2) operations, a negative count and a mode that is neither are
// -1 with EINVAL (22); a count of 0 is 0. LIO_NOP and a null pointer are passed over: the "zzz" of
// a LIO_NOP control block is not written. With LIO_NOWAIT each operation's own signal comes as it
// ends and the list's after them all (s10 then s12, si_code SI_ASYNCIO, -4, each with its value),
// before lio_listio returns; a null sig tells nothing. LIO_WAIT does not read sig: one asking for a
// thread is passed. With LIO_NOWAIT that sig is -1 with EAGAIN (11) and one that is no notification
// EINVAL, nothing done. An operation that fails makes the answer -1 with EIO (5), its error
// aio_error's (EBADF, 9), the other done; one whose function refuses it (SIGEV_THREAD) -1 with
// EAGAIN, the other done, and EAGAIN is the answer where another fails as well; an aio_lio_opcode
// that is none of the three is EINVAL to aio_error, -1 to aio_return, and EIO.
#include <aio.h>
#include <errno.h>
#include <unistd.h>
#include "test.h"
#include "fd_prelude.h"
#include "aio_prelude.h"
int main(void) {
    struct aiocb w, r, *list[3];
    struct sigevent ev;
    char buf[4];
    int fd = open("f", O_RDWR);

    memset(&w, 0, sizeof w); w.aio_fildes = fd; w.aio_sigevent.sigev_notify = SIGEV_NONE;
    r = w;
    w.aio_buf = (void *)"abc"; w.aio_nbytes = 3; w.aio_offset = 4; w.aio_lio_opcode = LIO_WRITE;
    r.aio_buf = buf; r.aio_nbytes = 4; r.aio_offset = 3; r.aio_lio_opcode = LIO_READ;
    list[0] = &w; list[1] = &r; list[2] = &w;
    E(lio_listio(LIO_WAIT, list, 2, NULL)); st(&w); st(&r); text(buf, 4); eol();
    E(lio_listio(LIO_WAIT, list, 3, NULL)); E(lio_listio(LIO_WAIT, list, -1, NULL)); E(lio_listio(2, list, 2, NULL));
    E(lio_listio(LIO_WAIT, list, 0, NULL)); eol();

    w.aio_lio_opcode = LIO_NOP; w.aio_buf = (void *)"zzz"; list[1] = NULL;
    E(lio_listio(LIO_WAIT, list, 2, NULL)); eol();

    catch(SIGUSR1); catch(SIGUSR2);
    w.aio_lio_opcode = LIO_WRITE; w.aio_buf = (void *)"XY"; w.aio_nbytes = 2; w.aio_offset = 0;
    list[1] = &r; r.aio_offset = 0;
    r.aio_sigevent.sigev_notify = SIGEV_SIGNAL; r.aio_sigevent.sigev_signo = SIGUSR1; r.aio_sigevent.sigev_value.sival_int = 1;
    memset(&ev, 0, sizeof ev); ev.sigev_notify = SIGEV_SIGNAL; ev.sigev_signo = SIGUSR2; ev.sigev_value.sival_int = 2;
    E(lio_listio(LIO_NOWAIT, list, 2, &ev)); st(&w); st(&r); text(buf, 4); eol();

    r.aio_sigevent.sigev_notify = SIGEV_NONE; ev.sigev_notify = SIGEV_THREAD;
    E(lio_listio(LIO_WAIT, list, 2, &ev)); E(lio_listio(LIO_NOWAIT, list, 2, NULL));
    w.aio_buf = (void *)"??";
    E(lio_listio(LIO_NOWAIT, list, 2, &ev)); ev.sigev_notify = 9; E(lio_listio(LIO_NOWAIT, list, 2, &ev)); eol();

    w.aio_fildes = 99; r.aio_offset = 5;
    E(lio_listio(LIO_WAIT, list, 2, NULL)); st(&w); st(&r); text(buf, 4); eol();

    w.aio_fildes = fd; w.aio_sigevent.sigev_notify = SIGEV_THREAD; r.aio_offset = 0;
    E(lio_listio(LIO_WAIT, list, 2, NULL)); st(&r); text(buf, 4); eol();

    w.aio_sigevent.sigev_notify = SIGEV_NONE; w.aio_lio_opcode = 7;
    E(lio_listio(LIO_WAIT, list, 2, NULL)); st(&w); eol();

    w.aio_lio_opcode = LIO_WRITE; w.aio_sigevent.sigev_notify = SIGEV_THREAD; r.aio_fildes = 99;
    E(lio_listio(LIO_WAIT, list, 2, NULL)); st(&r); eol();
    close(fd);
    return 0;
}
