/* The first quadrant's part of casin, casinh, cacos and cacosh. For finite a, b >= 0 and z = a + ib,
   with R = |z + 1|, S = |z - 1| and A = (R + S) / 2 (A >= 1, A >= a), the arcsine of z is
   asin(a / A) + i acosh A. This returns d + i acosh A, d = sqrt(A^2 - a^2), so that the real part of
   asin z is atan2(a, d) and that of acos(x + ib), |x| = a, is atan2(d, x). A - a and A - 1 are formed
   without cancellation: R - (a + 1) = b^2 / (R + a + 1), and S - (1 - a) = b^2 / (S + 1 - a) below
   a = 1 or S - (a - 1) = b^2 / (S + a - 1) from it. Below a = 1 acosh A is log1p of
   b (b c / 2 + sqrt(c (A + 1) / 2)), c = 1/(R + a + 1) + 1/(S + 1 - a), so a tiny b keeps its bits
   where b^2 would underflow; from a = 1, each b^2 / (S + a - 1) is b times b / (S + a - 1) <= b
   and 2(A - 1) is not halved before it is used, so at a = 1 with a subnormal b — S = b — neither
   overflows nor underflows. From |z| = 2^27, A is |z| to a relative 2^-54 and A^2 - a^2 is b^2 to
   as much, so d is b and acosh A is log 2|z|, clog's real part plus log 2, with no overflow. */
#include <complex.h>
#include <math.h>
#include "__complex.h"

double complex __yalibc_casin_k(double a, double b)
{
    double r, s, A, d, c, am1;

    if (a >= 0x1p27 || b >= 0x1p27)
        return CMPLX(b, creal(clog(CMPLX(a, b))) + 0x1.62e42fefa39efp-1);
    r = hypot(a + 1, b);
    s = hypot(a - 1, b);
    A = 0.5 * (r + s);
    if (a < 1) {
        d = sqrt((A + a) * (0.5 * (b * b / (r + (a + 1)) + (s + (1 - a)))));
        c = 1 / (r + (a + 1)) + 1 / (s + (1 - a));
        return CMPLX(d, log1p(b * (0.5 * b * c + sqrt(0.5 * c * (A + 1)))));
    }
    d = b == 0 ? 0.0 : sqrt(0.5 * (A + a) * (b * (b / (r + (a + 1))) + b * (b / (s + (a - 1)))));
    am1 = b * (b / (r + (a + 1))) + (s + (a - 1));
    return CMPLX(d, log1p(0.5 * am1 + sqrt(am1 * (A + 1) * 0.5)));
}
