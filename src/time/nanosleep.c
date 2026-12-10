/* nanosleep: waits for the interval *rqtp, measured by CLOCK_MONOTONIC (POSIX.1-2024 nanosleep,
   docs/libc.md § Clocks and sleeping), as clock_nanosleep does with no flags. Answers 0, or -1 with
   errno EINVAL for tv_nsec outside [0, 1e9), a negative tv_sec or a target that cannot read the
   clock. Nothing interrupts it, so *rmtp is never written. */
#include <errno.h>
#include <time.h>

int nanosleep(const struct timespec *rqtp, struct timespec *rmtp)
{
    int e = clock_nanosleep(CLOCK_MONOTONIC, 0, rqtp, rmtp);

    if (e) {
        errno = e;
        return -1;
    }
    return 0;
}
