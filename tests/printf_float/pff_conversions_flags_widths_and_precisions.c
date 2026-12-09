#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    double a = 1.5, b = -0.1, c = 123.456, d = 1e-5, z = 0.0, m = -0.0, h = 255.0, q = 1.0 / 3;
    printf("[%f][%e][%g][%a][%F][%E][%G][%A]\n", c, c, c, c, c, c, c, c);
    printf("[%f][%e][%g][%a][%f][%e][%g][%a]\n", z, z, z, z, m, m, m, m);
    printf("[%.0f][%.1f][%.3f][%.10f][%.20f][%.0e][%.1e][%.10e][%.20e]\n", q, q, q, q, q, q, q, q, q);
    printf("[%.0g][%.1g][%.2g][%.3g][%.10g][%.17g][%.20g][%g][%g]\n", c, c, c, c, c, c, c, d, 1e-4);
    printf("[%#f][%#.0f][%#e][%#.0e][%#g][%#.0g][%#.3g][%#a][%#.0a][%#x]\n", a, a, a, a, a, a, a, a, 1.0, 0);
    printf("[%+f][% f][%+e][% e][%+g][% g][%+a][% a][%+ f][% +e]\n", a, a, b, b, a, b, h, h, a, a);
    printf("[%12f][%-12f][%012f][%+012.3f][% 012.3e][%-+15.4e][%015g][%#015.3g][%20a][%-20A][%020a][%-020a]\n",
        b, b, b, a, a, c, c, d, h, h, h, h);
    printf("[%012e][%012g][%012a][%-012e][%0-12f][%-0+12f][%06.0f][%6.2e]\n", -c, -c, -h, c, a, a, -0.5, 1e100);
    printf("[%*.*f][%-*.*e][%.*g][%*f][%.*f][%.*e]\n", 10, 3, c, 12, 2, a, -1, q, -10, a, 0, 2.5, 2, 9.995);
    printf("[%lf][%Lf][%Le][%Lg][%La][%lg]\n", a, (long double)c, (long double)d, (long double)q, (long double)h, q);
    printf("[%5.1f][%-8.2e|][%+.3g][% .0e][%.0e][%.0e]\n", m, z, -1e-10, 9.5, 1.5, 2.5);
    printf("[%g][%g][%g][%g][%g][%g][%G][%g][%g][%g]\n", 100000.0, 1000000.0, 0.0001, 0.00001, 123456789.0, 1e100, 1e-100, 9.9999995, 999999.5, 0.00009999995);
    printf("[%.1g][%.2g][%#.1g][%#g][%g][%.3g][%#.3g][%g]\n", 9.5, 99.5, 0.0, 0.0, 1e-4, 1e-5, 100.0, 1e15);
    return 0;
}
