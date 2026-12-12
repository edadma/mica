/* msgsnd: sends a message to a queue (POSIX.1-2024). msgget gives no identifier, so msqid is not a
   queue's: it answers -1 with errno EINVAL. */
#include <sys/msg.h>
#include <errno.h>

int msgsnd(int msqid, const void *msgp, size_t msgsz, int msgflg)
{
    (void)msqid;
    (void)msgp;
    (void)msgsz;
    (void)msgflg;
    errno = EINVAL;
    return -1;
}
