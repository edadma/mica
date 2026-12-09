#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static void put_u(uint16_t v) { if (v >= 10) put_u(v / 10); putchar('0' + v % 10); }
static void pu(uint16_t v) { put_u(v); putchar(' '); }
static void pd(int16_t v) { if (v < 0) { putchar('-'); put_u((uint16_t)(0u - (uint16_t)v)); } else put_u((uint16_t)v); putchar(' '); }
static void ps(const char *s) { while (*s) putchar(*s++); }
static void nl(void) { putchar('\n'); }

#include <string.h>
#include <ctype.h>
static void sg(int r) { putchar(r < 0 ? '<' : r > 0 ? '>' : '='); putchar(' '); }
static void pp(const void *p, const void *base) { if (!p) ps("N "); else pd((int16_t)((const char *)p - (const char *)base)); }
static void pm(const void *p, uint16_t n) { const unsigned char *b = p; uint16_t i; for (i = 0; i < n; i++) pu(b[i]); nl(); }

