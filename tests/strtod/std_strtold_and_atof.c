// strtold is strtod (long double is binary64), and atof is strtod without an end pointer.
#include "test.h"
#include "std_prelude.h"
int main(void) {
    char *e; const char *s = "  -0x1.8p-1074junk"; union { long double d; uint64_t u; } x; union { double d; uint64_t u; } y;
    errno = 0; x.d = strtold(s, &e); hexn(x.u, 16); pd(errno == ERANGE); pd((int16_t)(e - s)); nl();
    x.d = strtold("2.2250738585072011e-308", 0); hexn(x.u, 16);
    y.d = atof("0.1"); hexn(y.u, 16); y.d = atof("1e400"); hexn(y.u, 16); y.d = atof("abc"); hexn(y.u, 16); nl();
    return 0;
}
