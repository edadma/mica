#include <limits.h>
static void put_ull(unsigned long long v) { if (v >= 10) put_ull(v / 10); putchar('0' + (int)(v % 10)); }
static void pull(unsigned long long v) { put_ull(v); putchar(' '); }
static void pll(long long v) { if (v < 0) { putchar('-'); put_ull(0ull - (unsigned long long)v); } else put_ull((unsigned long long)v); putchar(' '); }
static void hexs(uint64_t v, int n) { while (n-- > 0) putchar("0123456789abcdef"[(int)(v >> (4 * n)) & 15]); putchar(' '); }
static void pf(float f) { union { float f; uint32_t u; } x; x.f = f; hexs(x.u, 8); }
static void pdb(double d) { union { double d; uint64_t u; } x; x.d = d; hexs(x.u, 16); }

