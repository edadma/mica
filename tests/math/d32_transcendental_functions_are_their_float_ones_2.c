// With a binary32 `double` (`-mdouble=32`) every `double` and `long double` transcendental function of
// math.h answers exactly what its float one does, bit for bit and errno alike, at ordinary arguments and
// at edges: each is the `f` member under a second name.
#include "test.h"
#include "float_forms_prelude.h"
int main(void) {
    ONE(exp); ONE(exp2); ONE(expm1); ONE(log); ONE(log2); ONE(log10); ONE(log1p); ONE(cbrt); ONE(erf); ONE(erfc);
    ONE(lgamma); ONE(tgamma); TWO(pow, 2.5); TWO(hypot, 3.0);
    printf("%d %.9g %.9g\n", bad, exp(0.75), pow(0.75, 2.5));
    return 0;
}
