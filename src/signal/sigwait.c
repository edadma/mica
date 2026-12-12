/* sigwait: takes the lowest pending signal of *set, stores its number in *sig and answers 0; with
   none pending it waits until one is, a handler that runs meanwhile not ending the wait
   (POSIX.1-2024; the wait is __yalibc_sig_timedwait's). errno is left alone. */
#include <signal.h>
#include <errno.h>
#include "__signal.h"

int sigwait(const sigset_t *restrict set, int *restrict sig)
{
    siginfo_t si;
    int n;

    do
        n = __yalibc_sig_timedwait(set, &si, 0);
    while (n == -EINTR);
    *sig = n;
    return 0;
}
