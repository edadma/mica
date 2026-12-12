/* casinh, catanh, cacosh, cacos, casin and catan, each × f and l, at every line of Annex G.6.2.1–G.6.2.3
   and G.6.1.1 with their symmetries (casinh and catanh odd, every one with f(conj z) = conj(f(z))), so
   each line is met at every sign of x and y it implies, and casin and catan at the same lines through
   iz. A finite part is 2 or -2, either side of every branch cut, and each cut is crossed with both
   signed zeros; then the cuts' insides and the points ±1 and ±i, and z on an axis against the real
   functions. The signs G leaves open are README.md § complex.h's. */
#include "cx_prelude.h"

static double complex fd(int which, double complex z)
{
    switch (which) {
    case 0: return casinh(z);
    case 1: return catanh(z);
    case 2: return cacosh(z);
    case 3: return cacos(z);
    case 4: return casin(z);
    default: return catan(z);
    }
}

static float complex ff(int which, float complex z)
{
    switch (which) {
    case 0: return casinhf(z);
    case 1: return catanhf(z);
    case 2: return cacoshf(z);
    case 3: return cacosf(z);
    case 4: return casinf(z);
    default: return catanf(z);
    }
}

static long double complex fl(int which, long double complex z)
{
    switch (which) {
    case 0: return casinhl(z);
    case 1: return catanhl(z);
    case 2: return cacoshl(z);
    case 3: return cacosl(z);
    case 4: return casinl(z);
    default: return catanl(z);
    }
}

static void line(int w, double x, double y)
{
    printf("z");
    cx_part(x, 17);
    cx_part(y, 17);
    cx_dfl(" ->", fd(w, CMPLX(x, y)), ff(w, CMPLXF(x, y)), fl(w, CMPLXL(x, y)));
}

/* Whether d is re + i im (cx_same in each part), the float's fre + i fim and the long double's the
   double's. */
static int same(double complex d, float complex f, long double complex l, double re, double im, float fre, float fim)
{
    return cx_same(creal(d), re) && cx_same(cimag(d), im) && cx_same(crealf(f), fre) && cx_same(cimagf(f), fim) &&
        cx_same((double)creall(l), creal(d)) && cx_same((double)cimagl(l), cimag(d));
}

int main(void)
{
    static const char *const name[6] = {"casinh", "catanh", "cacosh", "cacos", "casin", "catan"};
    const double vs[] = {0.0, -0.0, 2.0, -2.0, INFINITY, -INFINITY, NAN};
    const double inside[][2] = {
        {0.5, 0.0}, {0.5, -0.0}, {-0.5, 0.0}, {-0.5, -0.0}, {0.0, 0.5}, {-0.0, 0.5}, {0.0, -0.5}, {-0.0, -0.5},
        {1.0, 0.0}, {1.0, -0.0}, {-1.0, 0.0}, {-1.0, -0.0}, {0.0, 1.0}, {-0.0, 1.0}, {0.0, -1.0}, {-0.0, -1.0},
    };
    const double fin[] = {0.25, 0.75, -0.5, 3.0, -7.0};
    int w;

    for (w = 0; w < 6; w++) {
        printf("%s\n", name[w]);
        for (unsigned i = 0; i < sizeof vs / sizeof vs[0]; i++)
            for (unsigned j = 0; j < sizeof vs / sizeof vs[0]; j++)
                if (!(isfinite(vs[i]) && vs[i] != 0 && isfinite(vs[j]) && vs[j] != 0))
                    line(w, vs[i], vs[j]);
        for (unsigned i = 0; i < sizeof inside / sizeof inside[0]; i++)
            if (!((w == 1 && inside[i][1] == 0 && fabs(inside[i][0]) == 1) ||
                  (w == 5 && inside[i][0] == 0 && fabs(inside[i][1]) == 1)))
                line(w, inside[i][0], inside[i][1]);
    }

    /* The poles: catanh(±1 ± i0) is ±∞ ± i0, catan(±0 ± i) ±0 ± i∞. */
    for (unsigned i = 8; i < 16; i++) {
        w = i < 12 ? 1 : 5;
        printf("pole %s ", name[w]);
        line(w, inside[i][0], inside[i][1]);
    }

    /* On an axis each is a real function where the real one is defined: casinh(x ± i0) asinh x,
       catanh(x ± i0) atanh x inside (-1, 1), cacosh(x ± i0) acosh x from 1, cacos(x ± i0) acos x and
       casin(x ± i0) asin x inside [-1, 1], catan(x ± i0) atan x, the zero part keeping y's sign (cacos's
       -y's); and casinh(±0 + iy) i asin y, catanh(±0 + iy) i atan y. */
    for (unsigned i = 0; i < sizeof fin / sizeof fin[0]; i++)
        for (unsigned j = 0; j < 2; j++) {
            double x = fin[i], z0 = vs[j];
            float xf = (float)x;

            printf("axis %g%s:", x, j ? " -0" : " +0");
            printf(" casinh %d", same(casinh(CMPLX(x, z0)), casinhf(CMPLXF(x, z0)), casinhl(CMPLXL(x, z0)),
                asinh(x), z0, (float)asinh(x), (float)z0));
            printf(" catan %d", same(catan(CMPLX(x, z0)), catanf(CMPLXF(x, z0)), catanl(CMPLXL(x, z0)),
                atan(x), z0, (float)atan(x), (float)z0));
            printf(" casinh-i %d", same(casinh(CMPLX(z0, x / 8)), casinhf(CMPLXF(z0, xf / 8)), casinhl(CMPLXL(z0, x / 8)),
                z0, asin(x / 8), (float)z0, (float)asin(x / 8)));
            printf(" catanh-i %d", same(catanh(CMPLX(z0, x)), catanhf(CMPLXF(z0, xf)), catanhl(CMPLXL(z0, x)),
                z0, atan(x), (float)z0, (float)atan(x)));
            if (fabs(x) < 1) {
                printf(" catanh %d", same(catanh(CMPLX(x, z0)), catanhf(CMPLXF(x, z0)), catanhl(CMPLXL(x, z0)),
                    atanh(x), z0, (float)atanh(x), (float)z0));
                printf(" cacos %d", same(cacos(CMPLX(x, z0)), cacosf(CMPLXF(x, z0)), cacosl(CMPLXL(x, z0)),
                    acos(x), -z0, (float)acos(x), (float)-z0));
                printf(" casin %d", same(casin(CMPLX(x, z0)), casinf(CMPLXF(x, z0)), casinl(CMPLXL(x, z0)),
                    asin(x), z0, (float)asin(x), (float)z0));
            }
            if (x > 1)
                printf(" cacosh %d", same(cacosh(CMPLX(x, z0)), cacoshf(CMPLXF(x, z0)), cacoshl(CMPLXL(x, z0)),
                    acosh(x), z0, (float)acosh(x), (float)z0));
            printf("\n");
        }

    /* Huge and tiny arguments: no overflow from z^2, no underflow from y^2. */
    /* A NaN's sign does not choose cacos(±∞ + iNaN)'s infinity: it is -i∞ for either. */
    cx_dfl("cacos(inf - iNaN):", cacos(CMPLX(INFINITY, -NAN)), cacosf(CMPLXF(INFINITY, -NAN)), cacosl(CMPLXL(INFINITY, -NAN)));
    cx_dfl("cacos(-inf - iNaN):", cacos(CMPLX(-INFINITY, -NAN)), cacosf(CMPLXF(-INFINITY, -NAN)), cacosl(CMPLXL(-INFINITY, -NAN)));

    cx_dfl("casinh(1e308 + i1e308):", casinh(CMPLX(1e308, 1e308)), casinhf(CMPLXF(3e38f, 3e38f)), casinhl(CMPLXL(1e308, 1e308)));
    cx_dfl("cacos(-1e308 + i1):", cacos(CMPLX(-1e308, 1.0)), cacosf(CMPLXF(-3e38f, 1.0f)), cacosl(CMPLXL(-1e308, 1.0)));
    cx_dfl("catanh(1e308 - i1e308):", catanh(CMPLX(1e308, -1e308)), catanhf(CMPLXF(3e38f, -3e38f)), catanhl(CMPLXL(1e308, -1e308)));
    cx_dfl("catanh(1 + i1e-300):", catanh(CMPLX(1.0, 1e-300)), catanhf(CMPLXF(1.0f, 1e-40f)), catanhl(CMPLXL(1.0, 1e-300)));
    cx_dfl("casin(1e-300 + i1e-300):", casin(CMPLX(1e-300, 1e-300)), casinf(CMPLXF(1e-40f, 1e-40f)), casinl(CMPLXL(1e-300, 1e-300)));
    cx_dfl("cacosh(1 + i1e-300):", cacosh(CMPLX(1.0, 1e-300)), cacoshf(CMPLXF(1.0f, 1e-40f)), cacoshl(CMPLXL(1.0, 1e-300)));
    return 0;
}
