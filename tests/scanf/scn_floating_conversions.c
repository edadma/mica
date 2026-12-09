// The floating conversions read strtod's subject sequences — decimal, hexadecimal, infinities and
// NaNs in either case — each rounded once from its digits: `%f` into a float straight from the
// decimal, `%lf` and `%Lf` into a double (C99 §7.19.6.2p12).
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    float f = 0;
    double d = 0;
    long double ld = 0;
    int k = 0;
    pd(sscanf("3.25", "%f", &f)); fbits(f); pd(sscanf("0.1", "%lf", &d)); dbits(d); pd(sscanf("-2.5", "%Lf", &ld)); dbits((double)ld); nl();
    sscanf("1e10", "%e", &f); fbits(f); sscanf("-0.0", "%g", &f); fbits(f); sscanf("0x1.8p1", "%a", &f); fbits(f);
    sscanf("0X.8P-1", "%E", &f); fbits(f); sscanf(" .5", "%f", &f); fbits(f); sscanf("5.", "%G", &f); fbits(f); nl();
    sscanf("inf", "%F", &f); fbits(f); sscanf("-INFINITY", "%lG", &d); dbits(d); sscanf("nan", "%A", &f); fbits(f);
    sscanf("-NaN(abc_1)", "%lf", &d); dbits(d); sscanf("+nan()", "%f", &f); fbits(f); sscanf("1e300", "%le", &d); dbits(d); nl();
    sscanf("1.00000005960464477539062500000000001", "%f", &f); fbits(f); sscanf("1.00000005960464477539062500000000001", "%lf", &d); dbits(d);
    pd(sscanf("1.2345", "%3f%d", &f, &k)); fbits(f); pd(k); pd(sscanf("1.5 7", "%*f%d", &k)); pd(k); nl();
    return 0;
}
