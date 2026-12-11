/* __yalibc_wait_until: the wait clock_nanosleep makes, the core's member of a port hook (docs/libc.md
   § Clocks and sleeping, § Porting): returns once clock_id reads *until or later, answering 0, or
   answers EINVAL when its stub cannot read it (-1, all ones). It reads the stub over and over, so it
   costs the processor the whole wait; a port may supply its own member of this name, a sleep of its
   system's or a low-power wait, which then takes this one's place.

   CLOCK_REALTIME, in whole seconds, reads *until or later once _time answers a second past
   until->tv_sec, or that second where tv_nsec is 0. Any other clock_id is CLOCK_MONOTONIC: *until is
   turned once into the first cycle count whose reading (__yalibc_clock's, rounded down) is *until or
   later, s r + ceil(ns r / 1e9) at a rate r, and _clock is read until it gets there; a time past
   what the count holds (from 61,489,146,912,365 s and 172,046,667 ns on Bitty8, about 1.9 million
   years) is never reached: the count's all ones is the stub's failure, so the wait ends only there,
   with EINVAL. */
#include "__port.h"
#include <errno.h>
#include "__time.h"

int __yalibc_wait_until(clockid_t clock_id, const struct timespec *until)
{
    if (clock_id == CLOCK_REALTIME) {
        for (;;) {
            time_t t = _time();

            if (t == -1)
                return EINVAL;
            if (t > until->tv_sec || (t == until->tv_sec && until->tv_nsec == 0))
                return 0;
        }
    } else {
        unsigned long long s = (unsigned long long)until->tv_sec, c, target;
        unsigned long long part = ((unsigned long long)until->tv_nsec * __YALIBC_CYCLES_PER_SECOND + 999999999U)
            / 1000000000U;

        if (s > ~0ULL / __YALIBC_CYCLES_PER_SECOND || part > ~0ULL - s * __YALIBC_CYCLES_PER_SECOND)
            target = ~0ULL;
        else
            target = s * __YALIBC_CYCLES_PER_SECOND + part;
        for (;;) {
            c = _clock();
            if (c == ~0ULL)
                return EINVAL;
            if (c >= target)
                return 0;
        }
    }
}
