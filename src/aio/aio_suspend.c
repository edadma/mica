/* aio_suspend: waits until one of the nent operations of list has ended, or timeout has passed
   (POSIX.1-2024). Every operation ends before the function that asked for it returns, so there is
   nothing to wait for: it answers 0 at once, list and timeout not read. */
#include <aio.h>

int aio_suspend(const struct aiocb *const list[], int nent, const struct timespec *timeout)
{
    (void)list;
    (void)nent;
    (void)timeout;
    return 0;
}
