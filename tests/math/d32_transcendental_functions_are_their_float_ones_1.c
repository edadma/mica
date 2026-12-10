// With a binary32 `double` (`-mdouble=32`) every `double` and `long double` transcendental function of
// math.h answers exactly what its float one does, bit for bit and errno alike, at ordinary arguments and
// at edges: each is the `f` member under a second name.
#include "test.h"
#include "float_forms_prelude.h"
int main(void) {
    ONE(sin); ONE(cos); ONE(tan); ONE(asin); ONE(acos); ONE(atan); ONE(sinh); ONE(cosh); ONE(tanh); ONE(asinh); ONE(acosh);
    ONE(atanh); TWO(atan2, -1.5);
    printf("%d %.9g\n", bad, sin(0.75));
    return 0;
}
