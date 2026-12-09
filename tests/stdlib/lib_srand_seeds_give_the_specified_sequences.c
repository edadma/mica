// Each seed, the least and the greatest among them, starts the generator's own sequence (the `.out` is
// written by `gen/rand.sysl`).
#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    unsigned seeds[4] = { 0, 42, 32768u, 65535u };
    int i, k;
    for (k = 0; k < 4; k++) { srand(seeds[k]); for (i = 0; i < 6; i++) pd(rand()); nl(); }
    return 0;
}
