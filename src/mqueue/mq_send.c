/* mq_send: adds a message to a queue (POSIX.1-2024). mq_open gives no descriptor, so mqdes is not a
   queue's: it answers -1 with errno EBADF. */
#include <mqueue.h>
#include <errno.h>

int mq_send(mqd_t mqdes, const char *msg_ptr, size_t msg_len, unsigned msg_prio)
{
    (void)mqdes;
    (void)msg_ptr;
    (void)msg_len;
    (void)msg_prio;
    errno = EBADF;
    return -1;
}
