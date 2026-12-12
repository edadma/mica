// devctl.h compiles alone, then sys/sem.h, which brings all of sys/ipc.h, then aio.h and mqueue.h,
// which bring signal.h's struct sigevent, time.h's struct timespec and fcntl.h's O_ flags. Prints
// sys/sem.h's SEM_UNDO (octal) and its seven commands, each different from sys/ipc.h's three and
// from one another; aio.h's three answers of aio_cancel, lio_listio's three operations and two
// modes; and whether mqueue.h's O_ flags and IPC_CREAT are there. Each structure has its members
// with POSIX's types, and each function the type its page gives: a pointer of that type takes it.
#include <devctl.h>
#include <sys/sem.h>
#include <aio.h>
#include <mqueue.h>
#include <stdio.h>
// aio_read and aio_write work over unistd.h's pread and pwrite, which are the program's own here and
// are never called.
ssize_t pread(int fd, void *buf, size_t n, off_t off) { (void)fd; (void)buf; (void)n; (void)off; return -1; }
ssize_t pwrite(int fd, const void *buf, size_t n, off_t off) { (void)fd; (void)buf; (void)n; (void)off; return -1; }
int main(void) {
    struct semid_ds sm;
    struct sembuf op;
    struct aiocb cb;
    struct mq_attr at;
    struct ipc_perm *perm = &sm.sem_perm;
    unsigned short *nsems = &sm.sem_nsems, *num = &op.sem_num;
    short *sop = &op.sem_op, *flg = &op.sem_flg;
    time_t *t1 = &sm.sem_otime, *t2 = &sm.sem_ctime;
    int *fildes = &cb.aio_fildes, *reqprio = &cb.aio_reqprio, *opcode = &cb.aio_lio_opcode;
    off_t *offset = &cb.aio_offset;
    volatile void **buf = &cb.aio_buf;
    size_t *nbytes = &cb.aio_nbytes;
    struct sigevent *ev = &cb.aio_sigevent;
    long *l1 = &at.mq_flags, *l2 = &at.mq_maxmsg, *l3 = &at.mq_msgsize, *l4 = &at.mq_curmsgs;
    pthread_attr_t *pa = NULL;
    int (*f1)(int, int, void *restrict, size_t, int *restrict) = posix_devctl;
    int (*f2)(int, int, int, ...) = semctl;
    int (*f3)(key_t, int, int) = semget;
    int (*f4)(int, struct sembuf *, size_t) = semop;
    int (*f5)(int, struct aiocb *) = aio_cancel, (*f6)(const struct aiocb *) = aio_error, (*f7)(int, struct aiocb *) = aio_fsync;
    int (*f8)(struct aiocb *) = aio_read, (*f9)(struct aiocb *) = aio_write;
    ssize_t (*f10)(struct aiocb *) = aio_return;
    int (*f11)(const struct aiocb *const [], int, const struct timespec *) = aio_suspend;
    int (*f12)(int, struct aiocb *restrict const [restrict], int, struct sigevent *restrict) = lio_listio;
    int (*f13)(mqd_t) = mq_close, (*f14)(mqd_t, struct mq_attr *) = mq_getattr, (*f15)(mqd_t, const struct sigevent *) = mq_notify;
    mqd_t (*f16)(const char *, int, ...) = mq_open;
    ssize_t (*f17)(mqd_t, char *, size_t, unsigned *) = mq_receive;
    int (*f18)(mqd_t, const char *, size_t, unsigned) = mq_send;
    int (*f19)(mqd_t, const struct mq_attr *restrict, struct mq_attr *restrict) = mq_setattr;
    ssize_t (*f20)(mqd_t, char *restrict, size_t, unsigned *restrict, const struct timespec *restrict) = mq_timedreceive;
    int (*f21)(mqd_t, const char *, size_t, unsigned, const struct timespec *) = mq_timedsend, (*f22)(const char *) = mq_unlink;

    (void)perm; (void)nsems; (void)num; (void)sop; (void)flg; (void)t1; (void)t2; (void)fildes; (void)reqprio; (void)opcode; (void)offset;
    (void)buf; (void)nbytes; (void)ev; (void)l1; (void)l2; (void)l3; (void)l4; (void)pa;
    (void)f1; (void)f2; (void)f3; (void)f4; (void)f5; (void)f6; (void)f7; (void)f8; (void)f9; (void)f10; (void)f11; (void)f12; (void)f13;
    (void)f14; (void)f15; (void)f16; (void)f17; (void)f18; (void)f19; (void)f20; (void)f21; (void)f22;
    printf("%o %d %d %d %d %d %d %d\n", SEM_UNDO, GETPID, GETVAL, GETALL, GETNCNT, GETZCNT, SETVAL, SETALL);
    printf("%d %d %d %d %d %d %d %d\n", AIO_CANCELED, AIO_NOTCANCELED, AIO_ALLDONE, LIO_READ, LIO_WRITE, LIO_NOP, LIO_WAIT, LIO_NOWAIT);
    printf("%d %d %d %d\n", (O_RDONLY | O_WRONLY | O_RDWR) != 0, O_CREAT != O_EXCL, O_NONBLOCK != 0, IPC_CREAT);
    return 0;
}
