/* mq_timedsend: adds a message to a queue, waiting for room until abstime at the latest
   (POSIX.1-2024). mq_open gives no descriptor, so mqdes is not a queue's: it answers -1 with errno
   EBADF at once, abstime not read. */
#include <mqueue.h>
#include <errno.h>

int mq_timedsend(mqd_t mqdes, const char *msg_ptr, size_t msg_len, unsigned msg_prio,
                 const struct timespec *abstime)
{
    (void)mqdes;
    (void)msg_ptr;
    (void)msg_len;
    (void)msg_prio;
    (void)abstime;
    errno = EBADF;
    return -1;
}
