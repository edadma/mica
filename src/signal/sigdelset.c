/* sigdelset: takes the signal signo out of *set and answers 0, or answers -1 with errno EINVAL,
   *set untouched, for a number that is no signal (POSIX.1-2024). */
#include <signal.h>
#include <errno.h>
#include "__signal.h"

int sigdelset(sigset_t *set, int signo)
{
    if (!__YALIBC_IS_SIGNAL(signo)) {
        errno = EINVAL;
        return -1;
    }
    *set &= ~__YALIBC_SIGBIT(signo);
    return 0;
}
