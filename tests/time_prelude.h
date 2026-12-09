#include <time.h>
static struct tm tm;
static void pll(long long v) { char b[24]; int n = 0; unsigned long long u = v < 0 ? 0ull - (unsigned long long)v : (unsigned long long)v; if (v < 0) putchar('-'); do { b[n++] = '0' + u % 10; u /= 10; } while (u); while (n) putchar(b[--n]); putchar(' '); }
static void show(void) { pd(tm.tm_sec); pd(tm.tm_min); pd(tm.tm_hour); pd(tm.tm_mday); pd(tm.tm_mon); pd(tm.tm_year); pd(tm.tm_wday); pd(tm.tm_yday); pd(tm.tm_isdst); nl(); }
static void clr(void) { tm.tm_sec = tm.tm_min = tm.tm_hour = tm.tm_mday = tm.tm_mon = tm.tm_year = tm.tm_wday = tm.tm_yday = tm.tm_isdst = -1; }
static void tr(const char *s, const char *f) { char *e; clr(); e = strptime(s, f, &tm); if (!e) { ps("N\n"); return; } pd((int16_t)(e - s)); show(); }

