// math.h's POSIX.1-2024 constants (each written to 36 digits): each M_ to nine significant digits and
// its l form, as double, the same; then relations a correctly rounded double holds exactly — π/2 and
// π/4 are π halved and quartered, 1/√2 is √2 halved, 2/π is 1/π doubled, 2/√π is 1/√π doubled — and
// the long double forms are long double constants (sizeof).
#include <math.h>
#include <stdio.h>
#define M(x) printf("%s %.9g %d\n", #x, x, (double)x##l == x)
int main(void) {
    M(M_E); M(M_EGAMMA); M(M_LOG2E); M(M_LOG10E); M(M_LN2); M(M_LN10); M(M_PHI); M(M_PI); M(M_PI_2); M(M_PI_4);
    M(M_1_PI); M(M_1_SQRTPI); M(M_2_PI); M(M_2_SQRTPI); M(M_SQRT2); M(M_SQRT3); M(M_SQRT1_2); M(M_SQRT1_3);
    printf("%d %d %d %d %d %d\n", M_PI_2 == M_PI / 2, M_PI_4 == M_PI / 4, M_SQRT1_2 == M_SQRT2 / 2,
           M_2_PI == M_1_PI * 2, M_2_SQRTPI == M_1_SQRTPI * 2, sizeof M_PIl == sizeof(long double));
    return 0;
}
