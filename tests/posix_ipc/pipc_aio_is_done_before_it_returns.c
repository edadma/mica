// aio.h with nothing to queue a request to (POSIX.1-2024 aio_read, aio_write, aio_error, aio_return,
// aio_fsync, aio_suspend, aio_cancel): the operation is done before its function returns 0, errno as
// it was (7), the file's own offset unmoved (0), and aio_error and aio_return tell how it went.
// f holds "0123456789" and a newline. A write of "hello" at 2 is 0 and 5; a read of 8 at 1 reads
// "1hello78"; a read at 9 gets the 2 bytes left and one at 50 none. A failed operation is still an
// accepted request: a negative offset's EINVAL (22) and a closed descriptor's EBADF (9) are
// aio_error's, with aio_return -1. SIGEV_SIGNAL's signal reaches its SA_SIGINFO handler before the
// function returns, with si_code SI_ASYNCIO (-4) and the value; blocked, it is queued and
// sigwaitinfo takes it with the same si_code and the value, or the handler is given them once the
// signal is unblocked — after a sigqueue sent before it, which keeps its own SI_QUEUE (-1) and
// value (111). SIGEV_THREAD is refused, -1 with
// EAGAIN (11), and a notification or signal number that is none with EINVAL, the statuses left as
// they were. aio_fsync of O_SYNC or O_DSYNC is done at once, 0 and 0, EBADF and -1 for a descriptor
// not open; any other op is -1 with EINVAL. aio_suspend returns 0 at once, with a timeout or
// without, and aio_cancel answers AIO_ALLDONE (2), or -1 with EBADF for a descriptor not open.
#include <aio.h>
#include <errno.h>
#include <unistd.h>
#include "test.h"
#include "fd_prelude.h"
#include "aio_prelude.h"
int main(void) {
    struct aiocb cb;
    sigset_t m;
    siginfo_t si;
    union sigval sv;
    char buf[8];
    const struct aiocb *list[1];
    struct timespec t = {5, 0};
    int fd = open("f", O_RDWR);

    memset(&cb, 0, sizeof cb); cb.aio_fildes = fd; cb.aio_sigevent.sigev_notify = SIGEV_NONE;
    cb.aio_buf = (void *)"hello"; cb.aio_nbytes = 5; cb.aio_offset = 2;
    E(aio_write(&cb)); st(&cb); pd((int16_t)lseek(fd, 0, SEEK_CUR)); eol();
    memset(buf, '.', 8); cb.aio_buf = buf; cb.aio_nbytes = 8; cb.aio_offset = 1;
    E(aio_read(&cb)); st(&cb); pd((int16_t)lseek(fd, 0, SEEK_CUR)); text(buf, 8); eol();
    cb.aio_offset = 9; E(aio_read(&cb)); st(&cb); cb.aio_offset = 50; E(aio_read(&cb)); st(&cb); eol();

    cb.aio_offset = -1; E(aio_read(&cb)); st(&cb);
    cb.aio_offset = 0; cb.aio_fildes = 99; E(aio_read(&cb)); st(&cb); E(aio_write(&cb)); st(&cb); eol();

    cb.aio_fildes = fd; cb.aio_nbytes = 3; catch(SIGUSR1);
    cb.aio_sigevent.sigev_notify = SIGEV_SIGNAL; cb.aio_sigevent.sigev_signo = SIGUSR1; cb.aio_sigevent.sigev_value.sival_int = 321;
    E(aio_read(&cb)); st(&cb); eol();
    E(aio_fsync(O_SYNC, &cb)); st(&cb); eol();
    sigemptyset(&m); sigaddset(&m, SIGUSR1); sigprocmask(SIG_BLOCK, &m, NULL);
    cb.aio_sigevent.sigev_value.sival_int = 654;
    E(aio_write(&cb)); st(&cb); pd(sigwaitinfo(&m, &si)); pd(si.si_code); pd(si.si_value.sival_int); eol();
    sv.sival_int = 111; E(sigqueue(getpid(), SIGUSR1, sv));
    cb.aio_sigevent.sigev_value.sival_int = 987;
    E(aio_read(&cb)); st(&cb); sigprocmask(SIG_UNBLOCK, &m, NULL); eol();

    cb.aio_sigevent.sigev_notify = SIGEV_THREAD;
    E(aio_read(&cb)); E(aio_write(&cb)); E(aio_fsync(O_DSYNC, &cb)); st(&cb); eol();
    cb.aio_sigevent.sigev_notify = 9; E(aio_read(&cb));
    cb.aio_sigevent.sigev_notify = SIGEV_SIGNAL; cb.aio_sigevent.sigev_signo = 0; E(aio_write(&cb));
    cb.aio_sigevent.sigev_signo = 99; E(aio_fsync(O_SYNC, &cb)); st(&cb); eol();

    cb.aio_sigevent.sigev_notify = SIGEV_NONE;
    E(aio_fsync(O_DSYNC, &cb)); st(&cb); E(aio_fsync(0, &cb)); E(aio_fsync(O_SYNC | O_DSYNC, &cb));
    cb.aio_fildes = 99; E(aio_fsync(O_SYNC, &cb)); st(&cb); eol();

    cb.aio_fildes = fd; list[0] = &cb;
    E(aio_suspend(list, 1, &t)); E(aio_suspend(list, 1, NULL)); E(aio_cancel(fd, &cb)); E(aio_cancel(fd, NULL)); E(aio_cancel(99, NULL)); eol();
    close(fd);
    return 0;
}
