/* posix_time/'s clock helpers, after test.h and tm_prelude.h: pull prints an unsigned long long; pts
   prints a timespec's seconds and nanoseconds; ts makes one; el is the nanoseconds from *a to *b; later says whether *b is *a or
   later. */
static void pull(unsigned long long u) { char b[24]; int n = 0; do { b[n++] = '0' + u % 10; u /= 10; } while (u); while (n) putchar(b[--n]); putchar(' '); }
static void pts(const struct timespec *t) { pll(t->tv_sec); pll(t->tv_nsec); }
static struct timespec ts(long long s, long ns) { struct timespec t; t.tv_sec = s; t.tv_nsec = ns; return t; }
static long long el(const struct timespec *a, const struct timespec *b) { return (b->tv_sec - a->tv_sec) * 1000000000LL + (b->tv_nsec - a->tv_nsec); }
static int later(const struct timespec *a, const struct timespec *b) { return b->tv_sec > a->tv_sec || (b->tv_sec == a->tv_sec && b->tv_nsec >= a->tv_nsec); }
