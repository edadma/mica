/* What chooses in tgmath.h's macros (C17 §7.25p3): every integer type is double; a qualified lvalue,
   an element, a call and an expression choose by their type after lvalue conversion; a macro's call
   is an argument of another's; and a macro's name with no `(` after it is still the function. */
#include <tgmath.h>
#include "tg_prelude.h"

enum colour { RED, GREEN = 4 };

struct fields { unsigned int bits : 5; };

static int calls;

static float a_float(void)
{
    calls++;
    return 4.0f;
}

int main(void)
{
    char ch = 4; signed char sc = 4; unsigned char uc = 4;
    short sh = 4; unsigned short us = 4; int in = 4; unsigned un = 4;
    long lo = 4; unsigned long ul = 4; long long ll = 4; unsigned long long ull = 4;
    _Bool bo = 1; enum colour co = GREEN; struct fields fs = { 4 };
    const float cf = 4.0f; volatile double vd = 4.0; const volatile long double cvl = 4.0L;
    float fa[2] = { 4.0f, 9.0f }; float *fp = fa;
    float f = 2.0f; long double l = 2.0L;
    double (*fn)(double) = sqrt;
    double (*fn2)(double, double) = pow;
    int k = 0, k2 = 0;

    tg_s("integers ");
    putchar(TG_TY(sqrt(ch))); putchar(TG_TY(sqrt(sc))); putchar(TG_TY(sqrt(uc))); putchar(TG_TY(sqrt(sh)));
    putchar(TG_TY(sqrt(us))); putchar(TG_TY(sqrt(in))); putchar(TG_TY(sqrt(un))); putchar(TG_TY(sqrt(lo)));
    putchar(TG_TY(sqrt(ul))); putchar(TG_TY(sqrt(ll))); putchar(TG_TY(sqrt(ull))); putchar(TG_TY(sqrt(bo)));
    putchar(TG_TY(sqrt(co))); putchar(TG_TY(sqrt(GREEN))); putchar(TG_TY(sqrt(fs.bits))); putchar(TG_TY(sqrt('a')));
    putchar(TG_TY(sqrt(4))); putchar(TG_TY(sqrt(4UL))); putchar(TG_TY(sqrt(sizeof(int))));
    tg_ok(sqrt(ch) == 2.0); tg_ok(sqrt(sc) == 2.0); tg_ok(sqrt(uc) == 2.0); tg_ok(sqrt(sh) == 2.0);
    tg_ok(sqrt(us) == 2.0); tg_ok(sqrt(in) == 2.0); tg_ok(sqrt(un) == 2.0); tg_ok(sqrt(lo) == 2.0);
    tg_ok(sqrt(ul) == 2.0); tg_ok(sqrt(ll) == 2.0); tg_ok(sqrt(ull) == 2.0); tg_ok(sqrt(bo) == 1.0);
    tg_ok(sqrt(co) == 2.0); tg_ok(sqrt(GREEN) == 2.0); tg_ok(sqrt(fs.bits) == 2.0);
    tg_end(0, 0);

    tg_s("integers in pairs ");
    putchar(TG_TY(pow(ch, f))); putchar(TG_TY(pow(f, ul))); putchar(TG_TY(pow(bo, l))); putchar(TG_TY(pow(l, ll)));
    putchar(TG_TY(pow(uc, us))); putchar(TG_TY(pow(f, f))); putchar(TG_TY(fma(sc, f, f))); putchar(TG_TY(fma(f, f, co)));
    putchar(TG_TY(fma(l, sh, f)));
    tg_ok(pow(ch, f) == 16.0);
    tg_ok(pow(f, ul) == 16.0);
    tg_ok(pow(l, ll) == 16.0L);
    tg_ok(pow(uc, us) == 256.0);
    tg_end(0, 0);

    tg_s("lvalues and expressions ");
    putchar(TG_TY(sqrt(cf))); putchar(TG_TY(sqrt(vd))); putchar(TG_TY(sqrt(cvl))); putchar(TG_TY(sqrt(fa[1])));
    putchar(TG_TY(sqrt(*fp))); putchar(TG_TY(sqrt(a_float()))); putchar(TG_TY(sqrt(f + 1))); putchar(TG_TY(sqrt(f * 2.0)));
    putchar(TG_TY(sqrt(f + l))); putchar(TG_TY(sqrt((float)in))); putchar(TG_TY(sqrt(in ? f : f))); putchar(TG_TY(sqrt(in ? f : in)));
    tg_ok(sqrt(cf) == 2.0f);
    tg_ok(sqrt(vd) == 2.0);
    tg_ok(sqrt(cvl) == 2.0L);
    tg_ok(sqrt(fa[1]) == 3.0f);
    tg_ok(sqrt(*fp++) == 2.0f);
    tg_ok(fp == fa + 1);
    tg_ok(sqrt(a_float()) == 2.0f);
    tg_ok(calls == 1);
    tg_end(0, 0);

    tg_s("a macro in a macro ");
    putchar(TG_TY(sin(cos(f)))); putchar(TG_TY(sqrt(pow(f, in)))); putchar(TG_TY(fabs(fma(f, f, l)))); putchar(TG_TY(pow(sqrt(f), fabs(in))));
    putchar(TG_TY(lrint(sqrt(f))));
    tg_ok(sin(cos((k++, f))) == sinf(cosf(f)));
    tg_ok(sqrt(pow((k++, f), (k2++, in))) == 4.0);
    tg_ok(fabs(fma((k++, f), -f, (k2++, l))) == 2.0L);
    tg_ok(pow(sqrt((k++, in)), fabs(-f)) == 4.0);
    tg_end(k + k2, 6);

    tg_s("the name alone ");
    putchar(TG_TY((sqrt)(f))); putchar(TG_TY(fn(f))); putchar(TG_TY((pow)(f, f))); putchar(TG_TY(fn2(f, f)));
    tg_ok(fn(in) == 2.0);
    tg_ok(fn2(f, f) == 4.0);
    tg_ok((sqrt)(in) == 2.0);
    tg_end(0, 0);

    /* The square root of 2 as a float is not the double's, where a double is wider. */
    tg_s("precision ");
    putchar(sizeof(sqrt(f)) == sizeof(float) ? 'f' : '?');
    putchar(sizeof(sqrt(2)) == sizeof(double) ? 'd' : '?');
    putchar(sizeof(sqrt(l)) == sizeof(long double) ? 'l' : '?');
    tg_ok(sqrt(f) == sqrtf(2.0f));
    tg_ok(sqrt(2) == (sqrt)(2.0));
    tg_ok(sizeof(double) == sizeof(float) || (double)sqrt(f) != sqrt(2));
    tg_ok(sizeof(double) == sizeof(float) || (double)pow(f, 0.5f) != pow(2, 0.5f));
    tg_ok(HUGE_VAL > 1.0 && isinf(INFINITY));
    tg_end(0, 0);
    return 0;
}
