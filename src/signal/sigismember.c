/* sigismember: answers 1 where the signal signo is in *set and 0 where it is not, or -1 with errno
   EINVAL for a number that is no signal (POSIX.1-2024). */
#include <signal.h>
#include <errno.h>
#include "__signal.h"

int sigismember(const sigset_t *set, int signo)
{
    if (!__YALIBC_IS_SIGNAL(signo)) {
        errno = EINVAL;
        return -1;
    }
    return (*set & __YALIBC_SIGBIT(signo)) != 0;
}
