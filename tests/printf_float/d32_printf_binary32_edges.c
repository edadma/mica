// The floating conversions over binary32's edges, the same under either `double`: the least subnormal's
// 105 significant digits in full and as all 149 of its decimals, the largest subnormal's 112, FLT_MAX's
// 39-digit integer, decimal ties to even, `%a` of a normal, a subnormal (normalized) and FLT_MAX with
// its rounding (ties to even, which the host does not do), inf and nan with the flags, and `%g`. Every
// expected value is host clang's printf on the same binary32 value, or C99's text where the host departs
// from it.
#include "test.h"
#include <float.h>
#include <math.h>
volatile float tiny = 0x1p-149f, big = FLT_MAX, tenth = 0.1f, third = 1.0f / 3.0f, sub = 0x1.fffffcp-127f, least = FLT_MIN;
volatile float inf = INFINITY, qnan = NAN, f = 2.75f, one5 = 1.5f, e38 = 1e38f, near2 = 1.999999f, h = 0x1.18p0f, top = 0x1.fffffep0f;
int main(void) {
    printf("%.104e\n", tiny);
    printf("%.149f\n", tiny);
    printf("%.111e\n", sub);
    printf("%.0f\n%f\n%e\n", big, big, big);
    printf("%a %A %.2a %.0a %a %a %a %.8a\n", tenth, big, tenth, one5, tiny, sub, least, tenth);
    printf("%.0f %.0f %.0f %.0f %.1f %.2f %.2f %.0e %.3e\n", 0.5f, 1.5f, 2.5f, 3.5f, 0.25f, 0.125f, 0.375f, 2.5f, 1.0625f);
    printf("[%+f] [%08.2f] [%-6F] [% e] [%+G] [%010a] [%5.1f]\n", inf, -inf, qnan, inf, qnan, -inf, inf);
    printf("%g %g %g %g %#g %e %f %+.3f\n", 100000.0f, 1e6f, 1e-4f, 1e-5f, 1.0f, 0.0f, -0.0f, 0.0f);
    printf("%f %e %g %.9g\n", tenth, third, third, tenth);
    printf("%.10g %f %e\n", 16777216.0f, tenth, e38);
    printf("%f %e %08.3f %-9.2e|\n", f, f, -f, f);
    printf("%.3a %.1a %.5a\n", near2, h, top);
    return 0;
}
