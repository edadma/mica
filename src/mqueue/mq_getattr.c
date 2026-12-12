/* mq_getattr: a message queue's attributes (POSIX.1-2024). mq_open gives no descriptor, so mqdes is
   not a queue's: it answers -1 with errno EBADF, *mqstat untouched. */
#include <mqueue.h>
#include <errno.h>

int mq_getattr(mqd_t mqdes, struct mq_attr *mqstat)
{
    (void)mqdes;
    (void)mqstat;
    errno = EBADF;
    return -1;
}
