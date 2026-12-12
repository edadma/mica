/* mq_notify: asks to be told when a message arrives on an empty queue, or with a null notification
   to be told no longer (POSIX.1-2024). mq_open gives no descriptor, so mqdes is not a queue's: it
   answers -1 with errno EBADF. */
#include <mqueue.h>
#include <errno.h>

int mq_notify(mqd_t mqdes, const struct sigevent *notification)
{
    (void)mqdes;
    (void)notification;
    errno = EBADF;
    return -1;
}
