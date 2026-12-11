/* ccosh, csinh and ctanh, each × f and l, at every line of Annex G.6.2.4, G.6.2.5 and G.6.2.6 with
   their symmetries (ccosh even, csinh and ctanh odd, each with conj(f(z)) = f(conj z)), so each line
   is met at every sign of x and y it implies. The signs G leaves open are README.md § complex.h's.
   ctanh(+0 + i∞) and ctanh(+0 + iNaN) are +0 + iNaN, as C17 gives them (DR 471). Then a zero x or y
   with a finite other part, where a part is the real function's value, and the parts that overflow
   only where their values do. */
#include "cx_prelude.h"

static double complex fd(int which, double complex z)
{
    return which == 0 ? ccosh(z) : which == 1 ? csinh(z) : ctanh(z);
}

static float complex ff(int which, float complex z)
{
    return which == 0 ? ccoshf(z) : which == 1 ? csinhf(z) : ctanhf(z);
}

static long double complex fl(int which, long double complex z)
{
    return which == 0 ? ccoshl(z) : which == 1 ? csinhl(z) : ctanhl(z);
}

/* Whether one function's three results have part `k` (0 real, 1 imaginary) the real function's value
   — kd the double's, kf the float's — and the other part a zero of one sign, the long double's result
   being the double's. */
static int real_fn(int k, double complex d, float complex f, long double complex l, double kd, float kf)
{
    double dk = k ? cimag(d) : creal(d), dz = k ? creal(d) : cimag(d);
    float fk = k ? cimagf(f) : crealf(f), fz = k ? crealf(f) : cimagf(f);

    return cx_same(dk, kd) && cx_same(fk, kf) && dz == 0 && cx_same(fz, (float)dz) &&
        cx_same((double)creall(l), creal(d)) && cx_same((double)cimagl(l), cimag(d));
}

int main(void)
{
    static const char *const name[3] = {"ccosh", "csinh", "ctanh"};
    const double xs[] = {0.0, -0.0, INFINITY, -INFINITY, NAN};
    const double ys[] = {0.0, -0.0, 1.0, 2.0, 4.0, -1.0, INFINITY, -INFINITY, NAN};
    const double more[][2] = {
        {1.0, INFINITY}, {1.0, -INFINITY}, {1.0, NAN}, {-1.0, INFINITY}, {-1.0, -INFINITY}, {-1.0, NAN},
    };
    const double fin[] = {1.0, 2.0, 4.0, -1.0};
    double complex d;
    float complex f;
    int w;

    for (w = 0; w < 3; w++) {
        printf("%s\n", name[w]);
        for (unsigned i = 0; i < sizeof xs / sizeof xs[0]; i++)
            for (unsigned j = 0; j < sizeof ys / sizeof ys[0]; j++) {
                double x = xs[i], y = ys[j];

                if (x == 0 && y != 0 && isfinite(y))
                    continue;
                printf("z");
                cx_part(x, 17);
                cx_part(y, 17);
                cx_dfl(" ->", fd(w, CMPLX(x, y)), ff(w, CMPLXF(x, y)), fl(w, CMPLXL(x, y)));
            }
        for (unsigned i = 0; i < sizeof more / sizeof more[0]; i++) {
            printf("z");
            cx_part(more[i][0], 17);
            cx_part(more[i][1], 17);
            cx_dfl(" ->", fd(w, CMPLX(more[i][0], more[i][1])), ff(w, CMPLXF(more[i][0], more[i][1])),
                fl(w, CMPLXL(more[i][0], more[i][1])));
        }
    }

    /* x ±0, y finite and nonzero: ccosh is cos y + i(±0 · sin y), csinh ±0 · cos y + i sin y, ctanh
       ±0 + i tan y — "same" where the nonzero part is the real function's, the zero printed. */
    for (unsigned i = 0; i < 2; i++)
        for (unsigned j = 0; j < sizeof fin / sizeof fin[0]; j++) {
            double x = xs[i], y = fin[j];
            float yf = (float)y;
            double complex c = ccosh(CMPLX(x, y)), s = csinh(CMPLX(x, y)), t = ctanh(CMPLX(x, y));

            printf("zero x");
            cx_part(x, 17);
            cx_part(y, 17);
            printf(": ccosh %d", real_fn(0, c, ccoshf(CMPLXF(x, y)), ccoshl(CMPLXL(x, y)), cos(y), cosf(yf)));
            cx_part(cimag(c), 17);
            printf(", csinh %d", real_fn(1, s, csinhf(CMPLXF(x, y)), csinhl(CMPLXL(x, y)), sin(y), sinf(yf)));
            cx_part(creal(s), 17);
            printf(", ctanh %d", real_fn(1, t, ctanhf(CMPLXF(x, y)), ctanhl(CMPLXL(x, y)), tan(y), tanf(yf)));
            cx_part(creal(t), 17);
            printf("\n");
        }

    /* y ±0, x finite: each is its real function, the imaginary part a zero of the sign its formula gives. */
    for (unsigned i = 0; i < sizeof fin / sizeof fin[0]; i++)
        for (unsigned j = 0; j < 2; j++) {
            double x = fin[i], y = xs[j];
            float xf = (float)x;
            double complex c = ccosh(CMPLX(x, y)), s = csinh(CMPLX(x, y)), t = ctanh(CMPLX(x, y));

            printf("zero y");
            cx_part(x, 17);
            cx_part(y, 17);
            printf(": ccosh %d", real_fn(0, c, ccoshf(CMPLXF(x, y)), ccoshl(CMPLXL(x, y)), cosh(x), coshf(xf)));
            cx_part(cimag(c), 17);
            printf(", csinh %d", real_fn(0, s, csinhf(CMPLXF(x, y)), csinhl(CMPLXL(x, y)), sinh(x), sinhf(xf)));
            cx_part(cimag(s), 17);
            printf(", ctanh %d", real_fn(0, t, ctanhf(CMPLXF(x, y)), ctanhl(CMPLXL(x, y)), tanh(x), tanhf(xf)));
            cx_part(cimag(t), 17);
            printf("\n");
        }

    /* Past cosh's overflow the parts are e^|x|/2 · (cos y, sin y), each overflowing only where it does. */
    d = ccosh(CMPLX(710.0, 1.0));
    f = ccoshf(CMPLXF(89.0f, 1.0f));
    printf("ccosh beyond cosh's overflow: %d %d %d %d\n", isfinite(creal(d)) && creal(d) > 0,
        isfinite(cimag(d)) && cimag(d) > 0, isfinite(crealf(f)) && crealf(f) > 0, isfinite(cimagf(f)) && cimagf(f) > 0);
    d = csinh(CMPLX(-710.0, 2.0));
    f = csinhf(CMPLXF(-89.0f, 2.0f));
    printf("csinh beyond sinh's overflow: %d %d %d %d\n", isfinite(creal(d)) && creal(d) > 0,
        isfinite(cimag(d)) && cimag(d) > 0, isfinite(crealf(f)) && crealf(f) > 0, isfinite(cimagf(f)) && cimagf(f) > 0);
    d = ccosh(CMPLX(1000.0, 1e-300));
    f = ccoshf(CMPLXF(150.0f, 1e-40f));
    printf("ccosh, one part overflowing:");
    cx_part(creal(d), 17);
    printf(" %d", isfinite(cimag(d)) && cimag(d) > 1e130);
    cx_part(crealf(f), 9);
    printf(" %d\n", isfinite(cimagf(f)) && cimagf(f) > 1e20f);
    cx_dfl("ccosh(1e6 + i1):", ccosh(CMPLX(1e6, 1.0)), ccoshf(CMPLXF(1e6f, 1.0f)), ccoshl(CMPLXL(1e6, 1.0)));
    cx_dfl("csinh(-1e6 + i4):", csinh(CMPLX(-1e6, 4.0)), csinhf(CMPLXF(-1e6f, 4.0f)), csinhl(CMPLXL(-1e6, 4.0)));

    /* ctanh with a large real part: ±1 + i (a tiny part with sin 2y's sign), never NaN. */
    d = ctanh(CMPLX(30.0, 1.0));
    f = ctanhf(CMPLXF(15.0f, 1.0f));
    printf("ctanh(30 + i1): %d %d, ctanhf(15 + i1): %d %d\n", creal(d) == 1, cimag(d) > 0 && cimag(d) < 1e-20,
        crealf(f) == 1, cimagf(f) > 0 && cimagf(f) < 1e-10f);
    d = ctanh(CMPLX(-30.0, 2.0));
    printf("ctanh(-30 + i2): %d %d\n", creal(d) == -1, cimag(d) < 0 && cimag(d) > -1e-20);
    cx_dfl("ctanh(800 + i2):", ctanh(CMPLX(800.0, 2.0)), ctanhf(CMPLXF(800.0f, 2.0f)), ctanhl(CMPLXL(800.0, 2.0)));
    cx_dfl("ctanh(-1e308 - i1):", ctanh(CMPLX(-1e308, -1.0)), ctanhf(CMPLXF(-1e38f, -1.0f)), ctanhl(CMPLXL(-1e308, -1.0)));
    return 0;
}
