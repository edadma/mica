// HUGE_VAL, HUGE_VALF, HUGE_VALL, INFINITY and NAN are constant expressions of their types, usable in
// a static initializer.
#include "test.h"
#include "mth_prelude.h"
static const double h = HUGE_VAL, n2 = NAN;
static const float hf = HUGE_VALF, i = INFINITY;
static const long double hl = HUGE_VALL;
int main(void) {
    pdb(h); pfb(hf); pdb((double)hl); pfb(i); pd(isnan(n2) != 0); pd((int16_t)sizeof(INFINITY)); pd((int16_t)sizeof(NAN)); pd((int16_t)sizeof(HUGE_VAL)); nl();
    return 0;
}
