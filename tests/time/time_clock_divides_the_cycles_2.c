// clock is the target's cycles over 300, the cycles in a millisecond tick, wrapping as an unsigned long,
// and (clock_t)-1 where the target counts none; a program may supply its own `_clock` (`docs/abi.md`
// § Stubs). Over the emulator's, the count starts near 0 and grows as the program runs.
#include "test.h"
#include "time_time_prelude.h"
int main(void) {
    clock_t a = clock(), b;
    volatile long i;
    for (i = 0; i < 1000; i++)
        ;
    b = clock();
    pd(a < 100); pd(b > a); pd(b - a < 1000); nl();
    return 0;
}
