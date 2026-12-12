/* sigpending: stores in *set the signals that are blocked and pending, and answers 0
   (POSIX.1-2024). */
#include <signal.h>
#include "__signal.h"

int sigpending(sigset_t *set)
{
    *set = __yalibc_sig_pending;
    return 0;
}
