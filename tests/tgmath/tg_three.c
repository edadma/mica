/* tgmath.h's fma, of three generic arguments, and the macros with an argument that is not generic
   (C17 §7.25p3, p5): frexp's and remquo's pointer, ldexp's and scalbn's int, scalbln's long and
   nexttoward's long double choose nothing, whatever type is written there. */
#include <tgmath.h>
#include "tg_prelude.h"

/* The four letters of fma(x, y, z) for z a float, a double, a long double and an int, and the four
   groups of them for y each of those. */
#define ROW3(x, y) do { \
        putchar(' '); putchar(TG_TY(fma(x, y, h))); putchar(TG_TY(fma(x, y, c))); putchar(TG_TY(fma(x, y, o))); putchar(TG_TY(fma(x, y, q))); \
    } while (0)
#define ROWS3(x) do { ROW3(x, g); ROW3(x, e); ROW3(x, n); ROW3(x, j); putchar('\n'); } while (0)

#define RQ(x, y) remquo(x, y, &quo)

int main(void)
{
    float f = 1.1f, g = 1.3f, h = 0.7f;
    double d = 1.1, e = 1.3, c = 0.7;
    long double l = 1.1L, n = 1.3L, o = 0.7L;
    int i = 3, j = 5, q = 7;
    long steps = 3;
    int k = 0, k2 = 0, k3 = 0;
    int ex[5], *p = ex, x0, quo, q0;

    tg_s("fma f");
    ROWS3(f);
    tg_s("fma d");
    ROWS3(d);
    tg_s("fma l");
    ROWS3(l);
    tg_s("fma i");
    ROWS3(i);
    tg_s("fma");
    tg_ok(fma((k++, f), (k2++, g), (k3++, h)) == fmaf(f, g, h));
    tg_ok(fma((k++, f), (k2++, g), (k3++, c)) == (fma)(f, g, c));
    tg_ok(fma((k++, f), (k2++, g), (k3++, q)) == (fma)(f, g, q));
    tg_ok(fma((k++, i), (k2++, g), (k3++, h)) == (fma)(i, g, h));
    tg_ok(fma((k++, f), (k2++, j), (k3++, h)) == (fma)(f, j, h));
    tg_ok(fma((k++, f), (k2++, n), (k3++, q)) == fmal(f, n, q));
    tg_ok(fma((k++, d), (k2++, j), (k3++, o)) == fmal(d, j, o));
    tg_ok(fma((k++, l), (k2++, g), (k3++, h)) == fmal(l, g, h));
    tg_ok(fma((k++, i), (k2++, j), (k3++, q)) == 22.0);
    /* The product of two floats is exact in a binary64 double and not in a float. */
    tg_ok(sizeof(double) == sizeof(float) || (double)fma(f, g, h) != (fma)(f, g, h));
    tg_ok(sizeof(double) == sizeof(float) || fma(f, g, 0) != (double)fmaf(f, g, 0));
    tg_end(k + k2 + k3, 27);

    k = 0;
    tg_s("frexp ");
    putchar(TG_TY(frexp(f, p))); putchar(TG_TY(frexp(d, p))); putchar(TG_TY(frexp(l, p))); putchar(TG_TY(frexp(i, p)));
    tg_ok(frexp((k++, f), p++) == frexpf(f, &x0) && ex[0] == x0);
    tg_ok(frexp((k++, d), p++) == (frexp)(d, &x0) && ex[1] == x0);
    tg_ok(frexp((k++, l), p++) == frexpl(l, &x0) && ex[2] == x0);
    tg_ok(frexp((k++, i), p++) == 0.75 && ex[3] == 2);
    tg_ok(p == ex + 4);
    tg_end(k, 4);

    k = k2 = 0;
    tg_s("ldexp ");
    putchar(TG_TY(ldexp(f, j))); putchar(TG_TY(ldexp(d, j))); putchar(TG_TY(ldexp(l, j))); putchar(TG_TY(ldexp(i, j)));
    putchar(' '); putchar(TG_TY(ldexp(f, steps))); putchar(TG_TY(ldexp(f, e))); putchar(TG_TY(ldexp(f, n))); putchar(TG_TY(ldexp(i, n)));
    tg_ok(ldexp((k++, f), (k2++, j)) == ldexpf(f, 5));
    tg_ok(ldexp((k++, d), (k2++, j)) == (ldexp)(d, 5));
    tg_ok(ldexp((k++, l), (k2++, j)) == ldexpl(l, 5));
    tg_ok(ldexp((k++, i), (k2++, j)) == 96.0);
    tg_end(k + k2, 8);

    k = k2 = 0;
    tg_s("scalbn ");
    putchar(TG_TY(scalbn(f, j))); putchar(TG_TY(scalbn(d, j))); putchar(TG_TY(scalbn(l, j))); putchar(TG_TY(scalbn(i, j)));
    putchar(' '); putchar(TG_TY(scalbn(f, steps))); putchar(TG_TY(scalbn(f, e))); putchar(TG_TY(scalbn(f, n))); putchar(TG_TY(scalbn(i, n)));
    tg_ok(scalbn((k++, f), (k2++, j)) == scalbnf(f, 5));
    tg_ok(scalbn((k++, d), (k2++, j)) == (scalbn)(d, 5));
    tg_ok(scalbn((k++, l), (k2++, j)) == scalbnl(l, 5));
    tg_ok(scalbn((k++, i), (k2++, j)) == 96.0);
    tg_end(k + k2, 8);

    k = k2 = 0;
    tg_s("scalbln ");
    putchar(TG_TY(scalbln(f, steps))); putchar(TG_TY(scalbln(d, steps))); putchar(TG_TY(scalbln(l, steps))); putchar(TG_TY(scalbln(i, steps)));
    putchar(' '); putchar(TG_TY(scalbln(f, j))); putchar(TG_TY(scalbln(f, e))); putchar(TG_TY(scalbln(f, n))); putchar(TG_TY(scalbln(i, n)));
    tg_ok(scalbln((k++, f), (k2++, steps)) == scalblnf(f, 3L));
    tg_ok(scalbln((k++, d), (k2++, steps)) == (scalbln)(d, 3L));
    tg_ok(scalbln((k++, l), (k2++, steps)) == scalblnl(l, 3L));
    tg_ok(scalbln((k++, i), (k2++, steps)) == 24.0);
    tg_end(k + k2, 8);

    k = k2 = k3 = 0;
    f = 5.5f; g = 1.5f; d = 5.5; e = 1.5; l = 5.5L; n = 1.5L; i = 7; j = 3;
    tg_s("remquo");
    TG_ROW2(RQ, f); TG_ROW2(RQ, d); TG_ROW2(RQ, l); TG_ROW2(RQ, i);
    tg_ok(remquo((k++, f), (k2++, g), (k3++, &quo)) == remquof(f, g, &q0) && quo == q0);
    tg_ok(remquo((k++, f), (k2++, e), (k3++, &quo)) == (remquo)(f, e, &q0) && quo == q0);
    tg_ok(remquo((k++, d), (k2++, n), (k3++, &quo)) == remquol(d, n, &q0) && quo == q0);
    tg_ok(remquo((k++, i), (k2++, g), (k3++, &quo)) == (remquo)(i, g, &q0) && quo == q0);
    tg_ok(remquo((k++, i), (k2++, j), (k3++, &quo)) == 1.0 && quo == 2);
    tg_end(k + k2 + k3, 15);

    k = k2 = 0;
    f = 1.0f; d = 1.0; l = 1.0L; i = 1; g = 2.0f; e = 2.0; n = 2.0L; j = 2;
    tg_s("nexttoward ");
    putchar(TG_TY(nexttoward(f, n))); putchar(TG_TY(nexttoward(d, n))); putchar(TG_TY(nexttoward(l, n))); putchar(TG_TY(nexttoward(i, n)));
    putchar(' '); putchar(TG_TY(nexttoward(f, g))); putchar(TG_TY(nexttoward(f, e))); putchar(TG_TY(nexttoward(f, j))); putchar(TG_TY(nexttoward(i, g)));
    tg_ok(nexttoward((k++, f), (k2++, n)) == nexttowardf(f, n));
    tg_ok(nexttoward((k++, d), (k2++, n)) == (nexttoward)(d, n));
    tg_ok(nexttoward((k++, l), (k2++, n)) == nexttowardl(l, n));
    tg_ok(nexttoward((k++, i), (k2++, n)) == (nexttoward)(1.0, n));
    tg_ok(nexttoward((k++, f), (k2++, e)) == nexttowardf(f, n));
    tg_ok(nexttoward((k++, f), (k2++, j)) == 1.0f + 0x1p-23f);
    tg_ok(sizeof(double) == sizeof(float) || nexttoward(i, g) == 1.0 + 0x1p-52);
    tg_end(k + k2, 12);
    return 0;
}
