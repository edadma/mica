// The options yalibc does not support fail as POSIX.1-2024 has them fail. No message queue can be
// opened: mq_open answers (mqd_t)-1 with ENOSYS (38), with O_CREAT's two arguments or without; no
// descriptor is then a queue's, so mq_close, mq_getattr, mq_setattr, mq_notify, mq_send,
// mq_timedsend, mq_receive and mq_timedreceive answer -1 with EBADF (9), the priority, the message
// buffer and the attributes untouched; no name is a queue's or a shared memory object's, so
// mq_unlink and shm_unlink answer -1 with ENOENT (2), and shm_open -1 with ENOSYS. posix_devctl
// answers ENOSYS as its return value, errno (7) and *dev_info_ptr left alone. Each pair: the answer,
// errno (0 before the call).
#include <mqueue.h>
#include <devctl.h>
#include <sys/mman.h>
#include <errno.h>
#include "test.h"
#include "fd_prelude.h"
#define E(x) (errno = 0, pd((int16_t)(x)), pd(errno))
int main(void) {
    struct mq_attr a, o;
    struct sigevent ev;
    struct timespec t = {0, 0};
    char m[8];
    unsigned prio = 77;
    int info = 55;
    mqd_t q;

    memset(&a, 0x5A, sizeof a); memset(&o, 0x5A, sizeof o); memset(m, 0x5A, sizeof m);
    memset(&ev, 0, sizeof ev); ev.sigev_notify = SIGEV_NONE;
    E(q = mq_open("/q", O_RDONLY)); pd(q == (mqd_t)-1);
    E(mq_open("/q", O_RDWR | O_CREAT | O_EXCL | O_NONBLOCK, 0600, NULL)); E(mq_open("/q", O_WRONLY | O_CREAT, 0600, &a)); eol();
    E(mq_close(q)); E(mq_close(0)); E(mq_getattr(0, &a)); E(mq_setattr(0, &a, &o)); E(mq_notify(0, &ev)); E(mq_notify(0, NULL)); eol();
    E(mq_send(0, "hi", 2, 1)); E(mq_timedsend(0, "hi", 2, 1, &t)); E(mq_receive(0, m, 8, &prio)); E(mq_timedreceive(0, m, 8, &prio, &t)); eol();
    pu(prio); pu((unsigned char)m[0]); pu((unsigned char)m[7]); pu(*(unsigned char *)&a); pu(*(unsigned char *)&o); eol();
    E(mq_unlink("/q")); E(shm_open("/s", O_RDWR | O_CREAT, 0600)); E(shm_unlink("/s")); eol();
    errno = 7; pd(posix_devctl(1, 0, m, 8, &info)); pd(errno); pd(info); pd(posix_devctl(-1, 0, NULL, 0, NULL)); pd(errno); eol();
    return 0;
}
