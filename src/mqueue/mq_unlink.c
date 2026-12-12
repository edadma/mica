/* mq_unlink: removes a message queue's name (POSIX.1-2024). No name is a queue's: it answers -1 with
   errno ENOENT. */
#include <mqueue.h>
#include <errno.h>

int mq_unlink(const char *name)
{
    (void)name;
    errno = ENOENT;
    return -1;
}
