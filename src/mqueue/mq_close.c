/* mq_close: closes a message queue descriptor (POSIX.1-2024). mq_open gives none, so mqdes is not a
   queue's: it answers -1 with errno EBADF. */
#include <mqueue.h>
#include <errno.h>

int mq_close(mqd_t mqdes)
{
    (void)mqdes;
    errno = EBADF;
    return -1;
}
