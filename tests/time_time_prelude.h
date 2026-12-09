#include <time.h>
#include <limits.h>
static void pll(long long v) { char b[24]; int n = 0; unsigned long long u = v < 0 ? 0ull - (unsigned long long)v : (unsigned long long)v; if (v < 0) putchar('-'); do { b[n++] = '0' + u % 10; u /= 10; } while (u); while (n) putchar(b[--n]); putchar(' '); }
static void ptm(const struct tm *t) { if (!t) { ps("N "); return; } pll(t->tm_year); pll(t->tm_mon); pll(t->tm_mday); pll(t->tm_hour); pll(t->tm_min); pll(t->tm_sec); pll(t->tm_wday); pll(t->tm_yday); pll(t->tm_isdst); }
static void gm(long long t) { time_t v = t; ptm(gmtime(&v)); nl(); }
static struct tm mk(int y, int mo, int d, int h, int mi, int s, int dst) { struct tm t; t.tm_year = y; t.tm_mon = mo; t.tm_mday = d; t.tm_hour = h; t.tm_min = mi; t.tm_sec = s; t.tm_isdst = dst; t.tm_wday = 99; t.tm_yday = 999; return t; }
static void sf(const char *f, const struct tm *t) { char b[64]; size_t n = strftime(b, sizeof b, f, t); pll(n); ps(b); nl(); }

