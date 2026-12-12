/* mq_receive: takes the oldest of the highest priority messages from a queue (POSIX.1-2024). mq_open
   gives no descriptor, so mqdes is not a queue's: it answers -1 with errno EBADF, the buffer and
   *msg_prio untouched. */
#include <mqueue.h>
#include <errno.h>

ssize_t mq_receive(mqd_t mqdes, char *msg_ptr, size_t msg_len, unsigned *msg_prio)
{
    (void)mqdes;
    (void)msg_ptr;
    (void)msg_len;
    (void)msg_prio;
    errno = EBADF;
    return -1;
}
