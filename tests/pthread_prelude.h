/* posix_pthread/'s, posix_semaphore/'s and posix_sched/'s helpers: en prints an error number, as a
   pthread function answers one, by its name, 0
   for none; eol ends a line with a '.' after the last value's space, so that no line of an
   expectation ends in a space. */
#include <errno.h>
static void en(int r) {
    ps(r == 0 ? "0" : r == EINVAL ? "EINVAL" : r == EAGAIN ? "EAGAIN" : r == EBUSY ? "EBUSY" : r == EDEADLK ? "EDEADLK" :
       r == EPERM ? "EPERM" : r == ESRCH ? "ESRCH" : r == ETIMEDOUT ? "ETIMEDOUT" : r == ENOTSUP ? "ENOTSUP" :
       r == ENOSYS ? "ENOSYS" : r == EOVERFLOW ? "EOVERFLOW" : "?");
    putchar(' ');
}
static void eol(void) { putchar('.'); nl(); }
