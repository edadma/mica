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

static void er(void) { ps(errno == EDOM ? "D " : errno == ERANGE ? "R " : errno == 0 ? "- " : "? "); errno = 0; }
int main(void) {
    double inf = db(0x7FF0000000000000ull), nan_ = db(0x7FF8000000000000ull), m = db(0x7FEFFFFFFFFFFFFFull);
    errno = 0;
    pdb(sqrt(-1.0)); er(); pdb(sqrt(-0.0)); er(); pdb(sqrt(-inf)); er(); pdb(sqrt(nan_)); er(); pfb(sqrtf(-2.0f)); er(); nl();
    pdb(fmod(1.0, 0.0)); er(); pdb(fmod(inf, 1.0)); er(); pdb(fmod(1.0, inf)); er(); pdb(remainder(inf, 2.0)); er(); pdb(remainder(1.0, -0.0)); er();
    pdb(fmod(nan_, 0.0)); er(); nl();
    pdb(ldexp(1.0, 1024)); er(); pdb(ldexp(-1.0, 5000)); er(); pdb(ldexp(1.0, -1074)); er(); pdb(ldexp(3.0, -1075)); er(); pdb(ldexp(1.0, -1076)); er();
    pdb(scalbn(1.0, -1022)); er(); pfb(scalbnf(1.0f, 128)); er(); pfb(scalbnf(3.0f, -150)); er(); pfb(scalbnf(1.0f, -149)); er(); nl();
    pd((int16_t)(ilogb(0.0) == FP_ILOGB0)); er(); pd((int16_t)(ilogb(inf) == INT_MAX)); er(); pd((int16_t)(ilogb(nan_) == FP_ILOGBNAN)); er();
    pd((int16_t)(FP_ILOGB0 == INT_MIN)); pd((int16_t)(FP_ILOGBNAN == INT_MIN)); pd((int16_t)(ilogbf(-0.0f) == INT_MIN)); er();
    pdb(logb(0.0)); er(); pdb(logb(-inf)); er(); pfb(logbf(-0.0f)); er(); nl();
    pln(lround(1e10)); er(); pln(lround(-3e9)); er(); pln(lrint(nan_)); er(); pln(llround(1e19)); er(); pln(llrint(-inf)); er();
    pln(lroundf(3e9f)); er(); pln(lround(2147483647.4)); er(); pln(lround(-2147483648.4)); er(); nl();
    pdb(nextafter(m, inf)); er(); pdb(nextafter(0.0, 1.0)); er(); pdb(nextafter(db(0x0010000000000000ull), 0.0)); er();
    pdb(nextafter(1.0, 2.0)); er(); pfb(nextafterf(0.0f, -1.0f)); er(); pfb(nexttowardf(fb(0x7F7FFFFFul), inf)); er(); nl();
    pdb(fdim(m, -m)); er(); pdb(fdim(inf, 1.0)); er(); pfb(fdimf(fb(0x7F7FFFFFul), -fb(0x7F7FFFFFul))); er(); nl();
    pdb(fma(inf, 0.0, 1.0)); er(); pdb(fma(inf, 1.0, -inf)); er(); pdb(fma(m, 2.0, 0.0)); er(); pdb(fma(0x1p-1022, 0x1p-30, 0.0)); er();
    pdb(fma(0x1p-1022, 0x1p-52, 0.0)); er(); pdb(fma(nan_, 0.0, inf)); er(); pfb(fmaf(fb(0x7F7FFFFFul), 2.0f, 0.0f)); er(); nl();
    pdb(fmax(-0.0, 0.0)); pdb(fmax(0.0, -0.0)); pdb(fmin(0.0, -0.0)); pdb(fmin(-0.0, 0.0)); pdb(fmax(nan_, nan_)); er(); nl();
    pdb(nan("")); pdb(nan("123")); pfb(nanf("x")); pdb(nanl("")); pdb(NAN); pfb(NAN); pfb(-NAN); er(); nl();
    pd((int16_t)(math_errhandling == MATH_ERRNO)); pd(MATH_ERRNO); pd(MATH_ERREXCEPT); pd((int16_t)sizeof(float_t)); pd((int16_t)sizeof(double_t)); nl();
    return 0;
}
