// sys/msg.h compiles alone and brings all of sys/ipc.h; sys/mman.h, sys/shm.h, sys/sem.h and
// sys/ipc.h come after it in any order, twice over. Prints sys/ipc.h's flags and commands (Linux's
// values, the flags in octal), sys/msg.h's MSG_NOERROR, sys/mman.h's protections, flags (MAP_ANON is
// MAP_ANONYMOUS), msync's and mlockall's flags and the five advices, whether MAP_FAILED and
// SHM_FAILED are (void *)-1, and sys/shm.h's flags and SHMLBA, a page. Each structure has its
// members with POSIX's types, and each function the type its page gives: a pointer of that type
// takes it.
#include <sys/msg.h>
#include <sys/mman.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/ipc.h>
#include <sys/mman.h>
#include <sys/msg.h>
#include <stdio.h>
int main(void) {
    struct ipc_perm perm;
    struct msqid_ds mq;
    struct shmid_ds sh;
    uid_t *u = &perm.uid, *cu = &perm.cuid;
    gid_t *g = &perm.gid, *cg = &perm.cgid;
    mode_t *mode = &perm.mode;
    struct ipc_perm *p1 = &mq.msg_perm, *p2 = &sh.shm_perm;
    msgqnum_t *qnum = &mq.msg_qnum;
    msglen_t *qbytes = &mq.msg_qbytes;
    pid_t *ls = &mq.msg_lspid, *lr = &mq.msg_lrpid, *lp = &sh.shm_lpid, *cp = &sh.shm_cpid;
    time_t *t1 = &mq.msg_stime, *t2 = &mq.msg_rtime, *t3 = &mq.msg_ctime, *t4 = &sh.shm_atime, *t5 = &sh.shm_dtime, *t6 = &sh.shm_ctime;
    size_t *segsz = &sh.shm_segsz;
    shmatt_t *nattch = &sh.shm_nattch;
    intptr_t ip = -1;
    key_t (*f1)(const char *, int) = ftok;
    int (*f2)(int, int, struct msqid_ds *) = msgctl;
    int (*f3)(key_t, int) = msgget;
    ssize_t (*f4)(int, void *, size_t, long, int) = msgrcv;
    int (*f5)(int, const void *, size_t, int) = msgsnd;
    void *(*f6)(int, const void *, int) = shmat;
    int (*f7)(int, int, struct shmid_ds *) = shmctl;
    int (*f8)(const void *) = shmdt;
    int (*f9)(key_t, size_t, int) = shmget;
    void *(*f10)(void *, size_t, int, int, int, off_t) = mmap;
    int (*f11)(void *, size_t) = munmap;
    int (*f12)(void *, size_t, int) = mprotect, (*f13)(void *, size_t, int) = msync, (*f14)(void *, size_t, int) = posix_madvise;
    int (*f15)(const void *, size_t) = mlock, (*f16)(const void *, size_t) = munlock;
    int (*f17)(int) = mlockall, (*f18)(void) = munlockall;
    int (*f19)(const char *, int, mode_t) = shm_open, (*f20)(const char *) = shm_unlink;

    (void)u; (void)cu; (void)g; (void)cg; (void)mode; (void)p1; (void)p2; (void)qnum; (void)qbytes; (void)ls; (void)lr; (void)lp; (void)cp;
    (void)t1; (void)t2; (void)t3; (void)t4; (void)t5; (void)t6; (void)segsz; (void)nattch;
    (void)f1; (void)f2; (void)f3; (void)f4; (void)f5; (void)f6; (void)f7; (void)f8; (void)f9; (void)f10; (void)f11; (void)f12; (void)f13;
    (void)f14; (void)f15; (void)f16; (void)f17; (void)f18; (void)f19; (void)f20;
    printf("%o %o %o %ld %d %d %d %o\n", IPC_CREAT, IPC_EXCL, IPC_NOWAIT, (long)IPC_PRIVATE, IPC_RMID, IPC_SET, IPC_STAT, MSG_NOERROR);
    printf("%d %d %d %d\n", PROT_NONE, PROT_READ, PROT_WRITE, PROT_EXEC);
    printf("%d %d %d %d %d\n", MAP_SHARED, MAP_PRIVATE, MAP_FIXED, MAP_ANONYMOUS, MAP_ANON == MAP_ANONYMOUS);
    printf("%d %d %d %d %d\n", MS_ASYNC, MS_INVALIDATE, MS_SYNC, MCL_CURRENT, MCL_FUTURE);
    printf("%d %d %d %d %d\n", POSIX_MADV_NORMAL, POSIX_MADV_RANDOM, POSIX_MADV_SEQUENTIAL, POSIX_MADV_WILLNEED, POSIX_MADV_DONTNEED);
    printf("%d %d %d\n", MAP_FAILED == (void *)-1, SHM_FAILED == (void *)ip, (int)sizeof(intptr_t) == (int)sizeof(void *));
    printf("%o %o %d\n", SHM_RDONLY, SHM_RND, SHMLBA);
    return 0;
}
