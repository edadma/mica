/* mq_open: opens a message queue, making it if asked (POSIX.1-2024). Message passing is not
   supported: no queue exists and none can be made, and it answers (mqd_t)-1 with errno ENOSYS; the
   mode and attributes O_CREAT takes are not read (README.md § Porting: a port with message queues
   replaces the ten functions together). */
#include <mqueue.h>
#include <errno.h>

mqd_t mq_open(const char *name, int oflag, ...)
{
    (void)name;
    (void)oflag;
    errno = ENOSYS;
    return (mqd_t)-1;
}
