/* sleep: waits for seconds seconds, measured by CLOCK_MONOTONIC (POSIX.1-2024 sleep, docs/libc.md
   § Clocks and sleeping), as clock_nanosleep does. Answers 0, nothing interrupting it, or seconds,
   all of them unslept, where the target cannot read the clock. */
#include <time.h>
#include <unistd.h>

unsigned sleep(unsigned seconds)
{
    struct timespec t;

    t.tv_sec = seconds;
    t.tv_nsec = 0;
    return clock_nanosleep(CLOCK_MONOTONIC, 0, &t, NULL) ? seconds : 0;
}
