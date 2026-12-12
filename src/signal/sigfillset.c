/* sigfillset: makes *set the set of every signal, the realtime ones too, and answers 0
   (POSIX.1-2024). */
#include <signal.h>
#include "__signal.h"

int sigfillset(sigset_t *set)
{
    *set = __YALIBC_SIG_ALL;
    return 0;
}
