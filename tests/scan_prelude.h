#include <errno.h>
#include <stddef.h>
static void show(const char *s, int n) { int i; for (i = 0; i < n; i++) putchar(s[i] ? s[i] : '.'); putchar(' '); }
static void fbits(float f) { union { float f; unsigned long u; } v; v.f = f; printf("%08lx ", v.u); }
static void dbits(double d) { union { double d; unsigned long long u; } v; v.d = d; printf("%016llx ", v.u); }

