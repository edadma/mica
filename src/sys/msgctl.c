/* msgctl: a message queue's status read, set or the queue removed (POSIX.1-2024). msgget gives no
   identifier, so msqid is not a queue's: it answers -1 with errno EINVAL. */
#include <sys/msg.h>
#include <errno.h>

int msgctl(int msqid, int cmd, struct msqid_ds *buf)
{
    (void)msqid;
    (void)cmd;
    (void)buf;
    errno = EINVAL;
    return -1;
}
