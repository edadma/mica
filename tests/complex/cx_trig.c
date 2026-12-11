/* ccos, csin and ctan, each × f and l, at the special values Annex G.6 gives them through ccos(z) =
   ccosh(iz), csin(z) = -i csinh(iz) and ctan(z) = -i ctanh(iz): every line of G.6.2.4–G.6.2.6 met at
   iz, at every sign of x and y. Then a real or imaginary z, where a part is the real function's value,
   and a large imaginary part. */
#include "cx_prelude.h"

static double complex fd(int which, double complex z)
{
    return which == 0 ? ccos(z) : which == 1 ? csin(z) : ctan(z);
}

static float complex ff(int which, float complex z)
{
    return which == 0 ? ccosf(z) : which == 1 ? csinf(z) : ctanf(z);
}

static long double complex fl(int which, long double complex z)
{
    return which == 0 ? ccosl(z) : which == 1 ? csinl(z) : ctanl(z);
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
    static const char *const name[3] = {"ccos", "csin", "ctan"};
    const double xs[] = {0.0, -0.0, 1.0, 2.0, 4.0, -1.0, INFINITY, -INFINITY, NAN};
    const double ys[] = {0.0, -0.0, INFINITY, -INFINITY, NAN};
    const double more[][2] = {
        {INFINITY, 1.0}, {INFINITY, -1.0}, {-INFINITY, 1.0}, {-INFINITY, -1.0}, {NAN, 1.0}, {NAN, -1.0},
    };
    const double fin[] = {1.0, 2.0, 4.0, -1.0};
    const double zero[] = {0.0, -0.0};
    double complex d;
    float complex f;
    int w;

    for (w = 0; w < 3; w++) {
        printf("%s\n", name[w]);
        for (unsigned i = 0; i < sizeof xs / sizeof xs[0]; i++)
            for (unsigned j = 0; j < sizeof ys / sizeof ys[0]; j++) {
                double x = xs[i], y = ys[j];

                if (y == 0 && x != 0 && isfinite(x))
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

    /* A real z: cos x, sin x and tan x, the imaginary part the zero printed. */
    for (unsigned i = 0; i < sizeof fin / sizeof fin[0]; i++)
        for (unsigned j = 0; j < 2; j++) {
            double x = fin[i], y = zero[j];
            float xf = (float)x;
            double complex c = ccos(CMPLX(x, y)), s = csin(CMPLX(x, y)), t = ctan(CMPLX(x, y));

            printf("real");
            cx_part(x, 17);
            cx_part(y, 17);
            printf(": ccos %d", real_fn(0, c, ccosf(CMPLXF(x, y)), ccosl(CMPLXL(x, y)), cos(x), cosf(xf)));
            cx_part(cimag(c), 17);
            printf(", csin %d", real_fn(0, s, csinf(CMPLXF(x, y)), csinl(CMPLXL(x, y)), sin(x), sinf(xf)));
            cx_part(cimag(s), 17);
            printf(", ctan %d", real_fn(0, t, ctanf(CMPLXF(x, y)), ctanl(CMPLXL(x, y)), tan(x), tanf(xf)));
            cx_part(cimag(t), 17);
            printf("\n");
        }

    /* An imaginary z: cosh y, i sinh y and i tanh y, the other part the zero printed. */
    for (unsigned i = 0; i < 2; i++)
        for (unsigned j = 0; j < sizeof fin / sizeof fin[0]; j++) {
            double x = zero[i], y = fin[j];
            float yf = (float)y;
            double complex c = ccos(CMPLX(x, y)), s = csin(CMPLX(x, y)), t = ctan(CMPLX(x, y));

            printf("imaginary");
            cx_part(x, 17);
            cx_part(y, 17);
            printf(": ccos %d", real_fn(0, c, ccosf(CMPLXF(x, y)), ccosl(CMPLXL(x, y)), cosh(y), coshf(yf)));
            cx_part(cimag(c), 17);
            printf(", csin %d", real_fn(1, s, csinf(CMPLXF(x, y)), csinl(CMPLXL(x, y)), sinh(y), sinhf(yf)));
            cx_part(creal(s), 17);
            printf(", ctan %d", real_fn(1, t, ctanf(CMPLXF(x, y)), ctanl(CMPLXL(x, y)), tanh(y), tanhf(yf)));
            cx_part(creal(t), 17);
            printf("\n");
        }

    /* A large imaginary part: ccos and csin finite past cosh's overflow, ctan i·sign(y) + (a tiny part
       with sin 2x's sign). */
    d = ccos(CMPLX(1.0, -710.0));
    f = csinf(CMPLXF(2.0f, 89.0f));
    printf("ccos(1 - i710): %d %d, csinf(2 + i89): %d %d\n", isfinite(creal(d)) && creal(d) > 0,
        isfinite(cimag(d)) && cimag(d) > 0, isfinite(crealf(f)) && crealf(f) > 0, isfinite(cimagf(f)) && cimagf(f) < 0);
    d = ctan(CMPLX(1.0, 30.0));
    f = ctanf(CMPLXF(2.0f, -15.0f));
    printf("ctan(1 + i30): %d %d, ctanf(2 - i15): %d %d\n", cimag(d) == 1, creal(d) > 0 && creal(d) < 1e-20,
        cimagf(f) == -1, crealf(f) < 0 && crealf(f) > -1e-10f);
    cx_dfl("ctan(2 + i800):", ctan(CMPLX(2.0, 800.0)), ctanf(CMPLXF(2.0f, 800.0f)), ctanl(CMPLXL(2.0, 800.0)));
    cx_dfl("csin(4 - i1e6):", csin(CMPLX(4.0, -1e6)), csinf(CMPLXF(4.0f, -1e6f)), csinl(CMPLXL(4.0, -1e6)));
    return 0;
}
