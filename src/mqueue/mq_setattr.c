/* mq_setattr: sets a message queue's flags and gives the attributes it had (POSIX.1-2024). mq_open
   gives no descriptor, so mqdes is not a queue's: it answers -1 with errno EBADF, *omqstat
   untouched. */
#include <mqueue.h>
#include <errno.h>

int mq_setattr(mqd_t mqdes, const struct mq_attr *restrict mqstat, struct mq_attr *restrict omqstat)
{
    (void)mqdes;
    (void)mqstat;
    (void)omqstat;
    errno = EBADF;
    return -1;
}
