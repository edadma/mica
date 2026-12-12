// clock is the cycles of the program's own `_clock` times `CLOCKS_PER_SEC` over the port's rate, rounded
// down and wrapping as a `clock_t`, and `(clock_t)-1` where `_clock` counts none. Each count is written
// from the rate `CLOCKS_PER_SEC` is known to divide here, 300 cycles a tick, and from `clock_t`'s own
// width, so the line holds whatever that is: a 1 is an answer equal to the ticks wanted.
#include "test.h"
#include <time.h>
static unsigned long long cycles;
unsigned long long _clock(void) { return cycles; }
static void ck(unsigned long long c, clock_t want) { cycles = c; pd(clock() == want); }
int main(void) {
    clock_t most = (clock_t)-1;
    ck(0, 0); ck(299, 0); ck(300, 1); ck(599, 1); ck(300000, 1000); ck(300ULL * 4000000000ULL + 299, (clock_t)4000000000ULL);
    ck(~0ULL, most); ck(~0ULL - 1, (clock_t)((~0ULL - 1) / 300)); ck(~0ULL / 2 + 12345, (clock_t)((~0ULL / 2 + 12345) / 300));
    pd(CLOCKS_PER_SEC == 1000); pd(most > 0); printf("|"); nl();
    return 0;
}
