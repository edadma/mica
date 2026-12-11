/* thrd_sleep: suspends the thread for at least *duration, as CLOCK_MONOTONIC measures it (C11
   §7.26.5.7), the wait clock_nanosleep's. Answers 0 once it has passed; -2, at once, for a duration
   clock_nanosleep refuses (tv_nsec outside [0, 1e9), a negative tv_sec) or a clock the target cannot
   read. Nothing interrupts the wait (no signal is delivered while it runs), so -1, the answer to an
   interruption, is never given, and *remaining, which only an interruption writes, never written.
   errno is left alone. */
#include <threads.h>

int thrd_sleep(const struct timespec *duration, struct timespec *remaining)
{
    return clock_nanosleep(CLOCK_MONOTONIC, 0, duration, remaining) ? -2 : 0;
}
