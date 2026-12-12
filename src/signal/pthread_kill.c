/* pthread_kill: sends the signal sig to the thread thread, or with sig 0 only checks that it could
   (POSIX.1-2024). The one thread is 1: the signal is sent as raise sends it and 0 answered. Any
   other thread answers ESRCH, a number that is neither 0 nor a signal EINVAL; errno is left
   alone. */
#include <signal.h>
#include <errno.h>
#include "__signal.h"

static const union sigval no_value;

int pthread_kill(pthread_t thread, int sig)
{
    if (sig != 0 && !__YALIBC_IS_SIGNAL(sig))
        return EINVAL;
    if (thread != 1)
        return ESRCH;
    if (sig != 0)
        __yalibc_sig_send(sig, SI_USER, no_value);
    return 0;
}
