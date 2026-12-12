/* mq_timedreceive: takes a message from a queue, waiting for one until abstime at the latest
   (POSIX.1-2024). mq_open gives no descriptor, so mqdes is not a queue's: it answers -1 with errno
   EBADF at once, abstime not read and the buffer and *msg_prio untouched. */
#include <mqueue.h>
#include <errno.h>

ssize_t mq_timedreceive(mqd_t mqdes, char *restrict msg_ptr, size_t msg_len, unsigned *restrict msg_prio,
                        const struct timespec *restrict abstime)
{
    (void)mqdes;
    (void)msg_ptr;
    (void)msg_len;
    (void)msg_prio;
    (void)abstime;
    errno = EBADF;
    return -1;
}
