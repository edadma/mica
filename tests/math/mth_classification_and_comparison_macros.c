#include "test.h"
#include <math.h>
#include <errno.h>
#include <limits.h>
static void hexb(const unsigned char *p, int n) { while (n-- > 0) { putchar("0123456789abcdef"[p[n] >> 4]); putchar("0123456789abcdef"[p[n] & 15]); } putchar(' '); }
static void pdb(double d) { union { double d; unsigned char b[8]; } x; x.d = d; if (d != d) ps(signbit(d) ? "-nan " : "nan "); else hexb(x.b, 8); }
static void pfb(float f) { union { float f; unsigned char b[4]; } x; x.f = f; if (f != f) ps(signbit(f) ? "-nan " : "nan "); else hexb(x.b, 4); }
static void pln(long long v) { union { long long v; unsigned char b[8]; } x; if (v < 0) { putchar('-'); v = -v; } x.v = v; hexb(x.b, 8); }
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }
static float fb(uint32_t u) { union { float f; uint32_t u; } x; x.u = u; return x.f; }
static uint64_t state;
static uint64_t next(void) { state = state * 6364136223846793005ull + 1442695040888963407ull; return state; }
/* A random double: any finite bit pattern when wide, else an exponent within 2^±64. */
static double rnd(int wide) {
    uint64_t u;
    do {
        u = next();
        if (!wide) u = (u & 0x800FFFFFFFFFFFFFull) | ((uint64_t)(1023 - 64 + (int)((u >> 40) % 129)) << 52);
    } while ((u >> 52 & 0x7FF) == 0x7FF);
    return db(u);
}
/* The double edges: zeros, subnormals, DBL_MIN, DBL_MAX, ±1, halves, the integers' edge at 2^52,
   infinities, a NaN, and a few ordinary values. */
static const uint64_t edge_bits[] = {
    0, 0x8000000000000000ull, 1, 0x8000000000000001ull, 0x000FFFFFFFFFFFFFull, 0x0010000000000000ull,
    0x7FEFFFFFFFFFFFFFull, 0xFFEFFFFFFFFFFFFFull, 0x3FF0000000000000ull, 0xBFF0000000000000ull,
    0x3FE0000000000000ull, 0xBFE0000000000000ull, 0x3FF8000000000000ull, 0x4004000000000000ull,
    0xC004000000000000ull, 0x3FDFFFFFFFFFFFFFull, 0x432FFFFFFFFFFFFFull, 0xC32FFFFFFFFFFFFFull,
    0x4330000000000000ull, 0x4330000000000001ull, 0x4340000000000000ull, 0x7FF0000000000000ull,
    0xFFF0000000000000ull, 0x7FF8000000000000ull, 0x4008000000000000ull, 0xC01D000000000000ull,
    0x3FB999999999999Aull, 0x7E37E43C8800759Cull, 0x4016000000000000ull, 0xC00C000000000000ull };
#define EDGES ((int)(sizeof edge_bits / sizeof edge_bits[0]))
/* The float edges likewise. */
static const uint32_t fedge_bits[] = {
    0, 0x80000000ul, 1, 0x80000001ul, 0x007FFFFFul, 0x00800000ul, 0x7F7FFFFFul, 0xFF7FFFFFul, 0x3F800000ul,
    0xBF800000ul, 0x3F000000ul, 0xBF000000ul, 0x3FC00000ul, 0x40200000ul, 0xC0200000ul, 0x3EFFFFFFul,
    0x4AFFFFFFul, 0xCAFFFFFFul, 0x4B000000ul, 0x4B000001ul, 0x4B800000ul, 0x7F800000ul, 0xFF800000ul,
    0x7FC00000ul, 0x40400000ul, 0xC0E80000ul, 0x3DCCCCCDul, 0x40B00000ul };
#define FEDGES ((int)(sizeof fedge_bits / sizeof fedge_bits[0]))

static int n;
static double dn(double x) { n++; return x; }
static void cls(int c) { ps(c == FP_NAN ? "N" : c == FP_INFINITE ? "I" : c == FP_ZERO ? "Z" : c == FP_SUBNORMAL ? "S" : c == FP_NORMAL ? "R" : "?"); }
int main(void) {
    int i, j;
    for (i = 0; i < EDGES; i++) {
        double x = db(edge_bits[i]);
        cls(fpclassify(x)); pd(isfinite(x) != 0); pd(isinf(x) != 0); pd(isnan(x) != 0); pd(isnormal(x) != 0); pd(signbit(x) != 0);
        cls(fpclassify((long double)x)); pd(signbit((long double)x) != 0);
        for (j = 0; j < EDGES; j += 4) {
            double y = db(edge_bits[j]);
            pd(isgreater(x, y) != 0); pd(isgreaterequal(x, y) != 0); pd(isless(x, y) != 0); pd(islessequal(x, y) != 0);
            pd(islessgreater(x, y) != 0); pd(isunordered(x, y) != 0);
        }
        nl();
    }
    for (i = 0; i < FEDGES; i++) {
        float x = fb(fedge_bits[i]);
        cls(fpclassify(x)); pd(isfinite(x) != 0); pd(isinf(x) != 0); pd(isnan(x) != 0); pd(isnormal(x) != 0); pd(signbit(x) != 0);
        pd(isless(x, 1.0f) != 0); pd(isunordered(x, 0.0f) != 0); nl();
    }
    n = 0;
    i = fpclassify(dn(1.0)) + isnan(dn(2.0)) + signbit(dn(-1.0)) + isgreater(dn(1.0), dn(2.0)) + islessgreater(dn(1.0), dn(2.0)) + isunordered(dn(0.0), dn(1.0));
    pd((int16_t)n); nl();
    return 0;
}
