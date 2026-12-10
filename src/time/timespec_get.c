/* timespec_get: the calendar time in *ts for base TIME_UTC, CLOCK_REALTIME's reading, whole seconds
   from the target's _time (C17 §7.27.2.5, POSIX.1-2024 timespec_get, docs/libc.md § Clocks and
   sleeping). Answers base, or 0, *ts untouched, for any other base or where _time answers -1. */
#include "__port.h"
#include <time.h>

int timespec_get(struct timespec *ts, int base)
{
    time_t t;

    if (base != TIME_UTC)
        return 0;
    t = _time();
    if (t == -1)
        return 0;
    ts->tv_sec = t;
    ts->tv_nsec = 0;
    return base;
}
