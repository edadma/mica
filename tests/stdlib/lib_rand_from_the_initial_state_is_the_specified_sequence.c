// From the initial state, as if seeded with 1, `rand` gives the sequence of the generator of
// `docs/libc.md` § Pseudo-random numbers (the `.out` is written by `gen/rand.sysl`).
#include "test.h"
#include "stdlib_prelude.h"
int main(void) { int i; for (i = 0; i < 12; i++) pd(rand()); nl(); return 0; }
