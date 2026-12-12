/* _Fork: fork without the fork handlers, for a signal handler (POSIX.1-2024). As fork: -1 with
   EAGAIN, no second process can be made. */
#include <unistd.h>
#include <errno.h>

pid_t _Fork(void)
{
    errno = EAGAIN;
    return -1;
}
