/* sched_yield: would let another thread run (POSIX.1-2024); there is none, so it answers 0. */
#include <sched.h>

int sched_yield(void)
{
    return 0;
}
