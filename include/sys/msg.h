/* POSIX.1-2024's sys/msg.h (README.md § Memory, IPC and asynchronous I/O): XSI message queues,
   with all of sys/ipc.h. No queue can be made — msgget answers -1 with errno ENOSYS — so no number
   is a queue's identifier: msgctl, msgsnd and msgrcv answer -1 with EINVAL. */
#ifndef _SYS_MSG_H
#define _SYS_MSG_H

#include <sys/ipc.h>

/* How many messages a queue holds, and how many bytes it may. */
typedef unsigned long msgqnum_t;
typedef unsigned long msglen_t;

/* msgrcv's flag: a message longer than asked for is cut short, not refused. */
#define MSG_NOERROR 010000

/* A queue's status. */
struct msqid_ds {
    struct ipc_perm msg_perm;
    msgqnum_t msg_qnum;
    msglen_t msg_qbytes;
    pid_t msg_lspid;
    pid_t msg_lrpid;
    time_t msg_stime;
    time_t msg_rtime;
    time_t msg_ctime;
};

int msgctl(int msqid, int cmd, struct msqid_ds *buf);
int msgget(key_t key, int msgflg);
ssize_t msgrcv(int msqid, void *msgp, size_t msgsz, long msgtyp, int msgflg);
int msgsnd(int msqid, const void *msgp, size_t msgsz, int msgflg);

#endif
