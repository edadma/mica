// With a binary32 `double` (`-mdouble=32`) the exact functions of math.h, the ones with integer results
// or pointer arguments compared directly, answer exactly what their float ones do.
#include "test.h"
#include "float_forms_prelude.h"
int main(void) {
    int i, q1, q2, e1, e2;
    double ip;
    float ipf;
    ONE(sqrt); ONE(fabs); ONE(floor); ONE(ceil); ONE(trunc); ONE(round); ONE(rint); ONE(nearbyint); ONE(logb);
    TWO(fmod, 0.7); TWO(remainder, 0.7); TWO(copysign, -2.0); TWO(fdim, 1.0); TWO(fmax, 1.0); TWO(fmin, 1.0); TWO(nextafter, 1.0);
    for (i = 0; i < 6; i++) {
        double x = xs[i];
        if (lround(x) != lroundf((float)x) || llrint(x) != llrintf((float)x) || ilogb(x) != ilogbf((float)x) || lrintl(x) != lrintf((float)x)) bad++;
        if (fma(x, x, 1.0) != fmaf((float)x, (float)x, 1.0f) || ldexp(x, 3) != ldexpf((float)x, 3) || scalbln(x, 4L) != scalblnf((float)x, 4L)) bad++;
        if (nexttoward(x, 0.0L) != nexttowardf((float)x, 0.0L) || remquo(x, 0.7, &q1) != remquof((float)x, 0.7f, &q2) || q1 != q2) bad++;
        if (frexp(x, &e1) != frexpf((float)x, &e2) || e1 != e2 || modf(x, &ip) != modff((float)x, &ipf) || ip != ipf) bad++;
    }
    printf("%d %.9g %a\n", bad, sqrtl(2.0L), nextafter(1.0, 2.0));
    return 0;
}
