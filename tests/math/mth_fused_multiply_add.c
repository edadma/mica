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

int main(void) {
    int i;
    double a = 0.1, b = 10.0, h = 1.0 + 0x1p-52, t = 0x1p-1022;
    pdb(fma(a, b, -a * b)); pdb(fma(h, h, -1.0)); pdb(fma(h, -h, h * h)); pdb(fma(1.0 + 0x1p-27, 1.0 - 0x1p-27, -1.0));
    pdb(fma(0x1p-1074, 0.5, 0.0)); pdb(fma(t, 0.75, -t)); pdb(fma(t, t, 0x1p-1074)); pdb(fma(0x1p1023, 2.0, -0x1p1023));
    pdb(fma(0x1p1023, 4.0, -0x1p1023)); pdb(fma(-0.0, 1.0, 0.0)); pdb(fma(0.0, -1.0, -0.0)); pdb(fma(1.0, -1.0, 1.0));
    pdb(fma(db(0x7FF0000000000000ull), 2.0, 1.0)); pdb(fma(2.0, 3.0, db(0xFFF0000000000000ull))); pdb(fma(1.0 + 0x1p-52, 1.0 + 0x1p-53 * 0, 0x1p-106));
    pdb(fma(0x1.fffffffffffffp0, 0x1.fffffffffffffp0, -0x1p2)); pdb(fma(3.0, 0x1p-1074, 0x1p-1074)); pdb(fmal(1.5, 2.5, 0.25));
    nl();
    pfb(fmaf(1.0f + 0x1p-23f, 1.0f + 0x1p-23f, -1.0f)); pfb(fmaf(0x1.000002p0f, 0x1.fffffep-1f, 0x1p-49f));
    pfb(fmaf(1.0f + 0x1p-12f, 1.0f + 0x1p-12f, 0x1p-48f)); pfb(fmaf(0x1p-126f, 0.25f, 0x1p-149f)); pfb(fmaf(0x1p127f, 2.0f, 0.0f));
    nl();
    state = 9;
    for (i = 0; i < 120; i++) {
        double x = rnd(i & 1), y = rnd(i & 2), z = (i & 4) ? rnd(0) : -x * y * (1.0 + 0x1p-40);
        pdb(fma(x, y, z));
        if (i % 6 == 5) nl();
    }
    for (i = 0; i < 120; i++) {
        float x = (float)rnd(0), y = (float)rnd(0), z = (i & 1) ? (float)rnd(0) : -x * y;
        pfb(fmaf(x, y, z));
        if (i % 8 == 7) nl();
    }
    return 0;
}
