#include <wchar.h>
#include <wctype.h>
#include <errno.h>
#include <limits.h>
static void pz(size_t r) { pd((int16_t)r); }
static void pb(const char *b, int n) { int i; for (i = 0; i < n; i++) pu((unsigned char)b[i]); }
static void pwn(const wchar_t *w, int n) { int i; for (i = 0; i < n; i++) pu((uint16_t)w[i]); }
static void pw(const wchar_t *s) { if (!s) ps("N"); else while (*s) putchar((int)*s++); putchar(' '); }
static void wp(const wchar_t *p, const wchar_t *base) { if (!p) ps("N "); else pd((int16_t)(p - base)); }

