// `rand_r` is rand's generator over the caller's state, stored back after each call — so from a seed it
// gives what rand gives after srand of it — each state its own: seeds 1, 0 and 65535 (POSIX.1-2024
// rand_r). The expected output is `tests/gen/rand.sysl`'s.
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    unsigned s = 1, t = 0, u = 65535;
    int i;
    for (i = 0; i < 4; i++) pd(rand_r(&s));
    pu(s);
    for (i = 0; i < 3; i++) pd(rand_r(&t));
    pu(t);
    for (i = 0; i < 3; i++) pd(rand_r(&u));
    pu(u);
    s = 77; srand(77);
    for (i = 0; i < 5; i++) pd(rand_r(&s) == rand());
    nl();
    return 0;
}
