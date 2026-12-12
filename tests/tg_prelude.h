/* tgmath/'s and tgmathhost/'s helpers. A program includes <tgmath.h> first, alone, then this.

   TG_TY(e) is a letter for e's type — f d l for the real floating types, F D L for the complex ones
   where there are any, i n q for int, long and long long — and e is not evaluated, so a line of
   letters shows which function each call of a macro chose by what the call returns. Each TG_ macro
   prints one line: the macro's name, the letters, then ` ok` where every value check held and every
   argument was evaluated exactly once (each call's arguments count themselves), or what failed.

   A value check compares the macro's call with the function it is to choose, called by name: (m)(x)
   is the function m, since a function-like macro's name not followed by `(` is not the macro. */
#include <stdio.h>

#ifdef __STDC_NO_COMPLEX__
#define TG_TY(e) _Generic((e), float: 'f', double: 'd', long double: 'l', int: 'i', long: 'n', long long: 'q', default: '?')
#else
#define TG_TY(e) _Generic((e), float: 'f', double: 'd', long double: 'l', int: 'i', long: 'n', long long: 'q', \
    float _Complex: 'F', double _Complex: 'D', long double _Complex: 'L', default: '?')
#endif

static int tg_failed;
static int tg_checks;

static inline void tg_s(const char *s)
{
    while (*s)
        putchar(*s++);
}

static inline void tg_n(int v)
{
    if (v >= 10)
        tg_n(v / 10);
    putchar('0' + v % 10);
}

/* One value check: the first that fails is remembered by its number on the line. */
static inline void tg_ok(int held)
{
    tg_checks++;
    if (!held && !tg_failed)
        tg_failed = tg_checks;
}

/* The line's end: `evaluated` argument evaluations were counted where `want` were written. */
static inline void tg_end(int evaluated, int want)
{
    if (tg_failed) {
        tg_s(" FAILED check ");
        tg_n(tg_failed);
    } else if (evaluated != want) {
        tg_s(" EVALUATED ");
        tg_n(evaluated);
        tg_s(" of ");
        tg_n(want);
    } else
        tg_s(" ok");
    putchar('\n');
    tg_failed = 0;
    tg_checks = 0;
}

/* A macro of one generic argument and a real function: a float, a double, a long double and an int
   (value iv) choose the f, the double, the l and the double function. */
#define TG_R1(m, v, iv) do { \
        float f = (float)(v); double d = (v); long double l = (v); int i = (iv); int k = 0; \
        tg_s(#m " "); \
        putchar(TG_TY(m(f))); putchar(TG_TY(m(d))); putchar(TG_TY(m(l))); putchar(TG_TY(m(i))); \
        tg_ok(m((k++, f)) == m##f(f)); \
        tg_ok(m((k++, d)) == (m)(d)); \
        tg_ok(m((k++, l)) == m##l(l)); \
        tg_ok(m((k++, i)) == (m)((double)i)); \
        tg_end(k, 4); \
    } while (0)

/* The four letters of m(x, y) for y a float, a double, a long double and an int. */
#define TG_ROW2(m, x) do { \
        putchar(' '); putchar(TG_TY(m(x, g))); putchar(TG_TY(m(x, e))); putchar(TG_TY(m(x, n))); putchar(TG_TY(m(x, j))); \
    } while (0)

/* A macro of two generic arguments and a real function: every pair of a float, a double, a long
   double and an int, a row for each first argument; then the values, f only where both are float, l
   where either is long double, double for the rest. */
#define TG_R2(m, a, b, ia, ib) do { \
        float f = (float)(a), g = (float)(b); double d = (a), e = (b); long double l = (a), n = (b); \
        int i = (ia), j = (ib); int k = 0, k2 = 0; \
        tg_s(#m); \
        TG_ROW2(m, f); TG_ROW2(m, d); TG_ROW2(m, l); TG_ROW2(m, i); \
        tg_ok(m((k++, f), (k2++, g)) == m##f(f, g)); \
        tg_ok(m((k++, f), (k2++, e)) == (m)(f, e)); \
        tg_ok(m((k++, d), (k2++, g)) == (m)(d, g)); \
        tg_ok(m((k++, f), (k2++, n)) == m##l(f, n)); \
        tg_ok(m((k++, l), (k2++, e)) == m##l(l, e)); \
        tg_ok(m((k++, i), (k2++, g)) == (m)((double)i, (double)g)); \
        tg_ok(m((k++, f), (k2++, j)) == (m)((double)f, (double)j)); \
        tg_ok(m((k++, i), (k2++, j)) == (m)((double)i, (double)j)); \
        tg_ok(m((k++, i), (k2++, n)) == m##l(i, n)); \
        tg_end(k + k2, 18); \
    } while (0)
