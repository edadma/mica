/* POSIX.1-2024's mqueue.h (README.md § Memory, IPC and asynchronous I/O): message queues, an
   option yalibc does not support (_POSIX_MESSAGE_PASSING is 0). No queue can be opened — mq_open
   answers (mqd_t)-1 with errno ENOSYS — so no mqd_t is a queue's descriptor and no name a queue's:
   the functions taking a descriptor answer -1 with EBADF, and mq_unlink -1 with ENOENT. fcntl.h comes
   with it for the O_ flags, and signal.h and time.h for struct sigevent and struct timespec, as
   POSIX allows. */
#ifndef _MQUEUE_H
#define _MQUEUE_H

#include <sys/types.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>

/* A message queue descriptor. */
typedef int mqd_t;

/* A queue's attributes: its flags (O_NONBLOCK), the most messages it holds, the longest message it
   takes, and how many it holds now. */
struct mq_attr {
    long mq_flags;
    long mq_maxmsg;
    long mq_msgsize;
    long mq_curmsgs;
};

int mq_close(mqd_t mqdes);
int mq_getattr(mqd_t mqdes, struct mq_attr *mqstat);
int mq_notify(mqd_t mqdes, const struct sigevent *notification);
mqd_t mq_open(const char *name, int oflag, ...);
ssize_t mq_receive(mqd_t mqdes, char *msg_ptr, size_t msg_len, unsigned *msg_prio);
int mq_send(mqd_t mqdes, const char *msg_ptr, size_t msg_len, unsigned msg_prio);
int mq_setattr(mqd_t mqdes, const struct mq_attr *restrict mqstat, struct mq_attr *restrict omqstat);
ssize_t mq_timedreceive(mqd_t mqdes, char *restrict msg_ptr, size_t msg_len, unsigned *restrict msg_prio,
                        const struct timespec *restrict abstime);
int mq_timedsend(mqd_t mqdes, const char *msg_ptr, size_t msg_len, unsigned msg_prio,
                 const struct timespec *abstime);
int mq_unlink(const char *name);

#endif
