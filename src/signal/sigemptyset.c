/* sigemptyset: makes *set the set of no signal and answers 0 (POSIX.1-2024). */
#include <signal.h>

int sigemptyset(sigset_t *set)
{
    *set = 0;
    return 0;
}
