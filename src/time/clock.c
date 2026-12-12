/* clock: the processor time the program has used, in CLOCKS_PER_SEC ticks (C99 §7.23.2.1): the
   target's cycles since reset (_clock) times CLOCKS_PER_SEC over __YALIBC_CYCLES_PER_SECOND, rounded
   down, the count wrapping with clock_t; -1 where the target counts no cycles.

   The ticks are exact for any 64-bit count c at any rate r the check below allows, a rate under
   CLOCKS_PER_SEC or no multiple of it among them: c = q r + m with m < r, so c CLOCKS_PER_SEC / r is
   q CLOCKS_PER_SEC + m CLOCKS_PER_SEC / r. m CLOCKS_PER_SEC is below r CLOCKS_PER_SEC, which fits an
   unsigned long long at every rate __yalibc_clock's own check allows (the same bounds, held here too
   for a program that calls clock alone); q CLOCKS_PER_SEC may pass it only where the ticks have
   already wrapped clock_t, and wraps as they do. */
#include "__port.h"
#include <time.h>

typedef char __yalibc_clock_rate_fits[__YALIBC_CYCLES_PER_SECOND >= 2 && __YALIBC_CYCLES_PER_SECOND <= 18446744073ULL ? 1 : -1];

clock_t clock(void)
{
    unsigned long long c = _clock(), q;

    if (c == (unsigned long long)-1)
        return (clock_t)-1;
    q = c / __YALIBC_CYCLES_PER_SECOND;
    return (clock_t)(q * CLOCKS_PER_SEC + (c - q * __YALIBC_CYCLES_PER_SECOND) * CLOCKS_PER_SEC / __YALIBC_CYCLES_PER_SECOND);
}
