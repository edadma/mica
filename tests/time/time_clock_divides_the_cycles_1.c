// clock is the target's cycles over 300, the cycles in a millisecond tick, wrapping as an unsigned long,
// and (clock_t)-1 where the target counts none; a program may supply its own `_clock` (`docs/abi.md`
// § Stubs). Over the emulator's, the count starts near 0 and grows as the program runs.
#include "test.h"
#include "time_time_prelude.h"
static unsigned long long cycles;
unsigned long long _clock(void) { return cycles; }
static void ck(unsigned long long c) { cycles = c; pll((long long)clock()); }
int main(void) {
    pd(CLOCKS_PER_SEC); pd(sizeof(clock_t)); pd(sizeof(time_t)); pd((clock_t)-1 > 0); nl();
    ck(0); ck(299); ck(300); ck(599); ck(300000); ck(300ULL * 4294967295ULL + 299); ck(300ULL * 4294967296ULL + 600);
    ck(~0ULL); ck(~0ULL - 1); nl();
    return 0;
}
