/* msgrcv: takes a message from a queue (POSIX.1-2024). msgget gives no identifier, so msqid is not a
   queue's: it answers -1 with errno EINVAL. */
#include <sys/msg.h>
#include <errno.h>

ssize_t msgrcv(int msqid, void *msgp, size_t msgsz, long msgtyp, int msgflg)
{
    (void)msqid;
    (void)msgp;
    (void)msgsz;
    (void)msgtyp;
    (void)msgflg;
    errno = EINVAL;
    return -1;
}
