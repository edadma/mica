/* tgmath.h's macros on complex arguments (C17 §7.25p3–p6), on the host, which has complex types: a
   complex argument chooses the complex function of its type; in pow a complex argument on either
   side makes the choice complex, of the type the two give together, an integer counting as double;
   and carg, cimag, conj, cproj and creal, which have no real function, choose a complex one for a
   real argument too. */
#include <tgmath.h>
#include "tg_prelude.h"

/* A macro with a real and a complex function, the complex one named cm. The last check is that the
   float complex function's result is not the double complex one's of the same argument. */
#define C1(m, cm) do { \
        float complex F = CMPLXF(0.3f, 0.7f); double complex D = CMPLX(0.3, 0.7); long double complex L = CMPLXL(0.3L, 0.7L); \
        int k = 0; \
        tg_s(#m " "); \
        putchar(TG_TY(m(F))); putchar(TG_TY(m(D))); putchar(TG_TY(m(L))); \
        tg_ok(m((k++, F)) == cm##f(F)); \
        tg_ok(m((k++, D)) == (cm)(D)); \
        tg_ok(m((k++, L)) == cm##l(L)); \
        tg_ok((double complex)m(F) != (cm)(F)); \
        tg_end(k, 3); \
    } while (0)

/* A macro with a complex function alone, on each real type, an int and each complex type. */
#define CO(m) do { \
        float f = -1.5f; double d = -1.5; long double l = -1.5L; int i = -2; \
        float complex F = CMPLXF(-1.5f, 2.5f); double complex D = CMPLX(-1.5, 2.5); long double complex L = CMPLXL(-1.5L, 2.5L); \
        int k = 0; \
        tg_s(#m " "); \
        putchar(TG_TY(m(f))); putchar(TG_TY(m(d))); putchar(TG_TY(m(l))); putchar(TG_TY(m(i))); \
        putchar(TG_TY(m(F))); putchar(TG_TY(m(D))); putchar(TG_TY(m(L))); \
        tg_ok(m((k++, f)) == m##f(f)); \
        tg_ok(m((k++, d)) == (m)(d)); \
        tg_ok(m((k++, l)) == m##l(l)); \
        tg_ok(m((k++, i)) == (m)((double)i)); \
        tg_ok(m((k++, F)) == m##f(F)); \
        tg_ok(m((k++, D)) == (m)(D)); \
        tg_ok(m((k++, L)) == m##l(L)); \
        tg_end(k, 7); \
    } while (0)

/* The seven letters of pow(x, y) for y of each real type, an int and each complex type. */
#define ROWC(x) do { \
        putchar(' '); putchar(TG_TY(pow(x, g))); putchar(TG_TY(pow(x, e))); putchar(TG_TY(pow(x, n))); putchar(TG_TY(pow(x, j))); \
        putchar(TG_TY(pow(x, G))); putchar(TG_TY(pow(x, E))); putchar(TG_TY(pow(x, N))); \
    } while (0)

int main(void)
{
    float f = 1.5f, g = 2.5f; double d = 1.5, e = 2.5; long double l = 1.5L, n = 2.5L; int i = 2, j = 3;
    float complex F = CMPLXF(1.5f, 0.5f), G = CMPLXF(0.5f, 1.5f), H = CMPLXF(0.3f, 0.7f);
    double complex D = CMPLX(1.5, 0.5), E = CMPLX(0.5, 1.5);
    long double complex L = CMPLXL(1.5L, 0.5L), N = CMPLXL(0.5L, 1.5L);
    int k = 0, k2 = 0;

    C1(acos, cacos);
    C1(asin, casin);
    C1(atan, catan);
    C1(acosh, cacosh);
    C1(asinh, casinh);
    C1(atanh, catanh);
    C1(cos, ccos);
    C1(sin, csin);
    C1(tan, ctan);
    C1(cosh, ccosh);
    C1(sinh, csinh);
    C1(tanh, ctanh);
    C1(exp, cexp);
    C1(log, clog);
    C1(sqrt, csqrt);
    C1(fabs, cabs);

    tg_s("pow");
    ROWC(f); ROWC(d); ROWC(l); ROWC(i); ROWC(F); ROWC(D); ROWC(L);
    tg_ok(pow((k++, F), (k2++, G)) == cpowf(F, G));
    tg_ok(pow((k++, f), (k2++, E)) == cpow(f, E));
    tg_ok(pow((k++, F), (k2++, g)) == cpowf(F, g));
    tg_ok(pow((k++, i), (k2++, G)) == cpow(i, G));
    tg_ok(pow((k++, F), (k2++, j)) == cpow(F, j));
    tg_ok(pow((k++, l), (k2++, G)) == cpowl(l, G));
    tg_ok(pow((k++, F), (k2++, e)) == cpow(F, e));
    tg_ok(pow((k++, D), (k2++, n)) == cpowl(D, n));
    tg_ok(pow((k++, d), (k2++, e)) == (pow)(d, e));
    tg_ok((double complex)pow(F, G) != cpow(F, G));
    tg_ok((double complex)pow(H, j) != (double complex)cpowf(H, j));
    tg_end(k + k2, 18);

    CO(carg);
    CO(cimag);
    CO(conj);
    CO(cproj);
    CO(creal);

    /* A real argument is a complex number with a zero imaginary part. */
    tg_s("real arguments ");
    putchar(sizeof(creal(2.0f)) == sizeof(float) ? 'f' : '?');
    putchar(sizeof(cimag(2)) == sizeof(double) ? 'd' : '?');
    putchar(sizeof(conj(2.0f)) == sizeof(float complex) ? 'F' : '?');
    putchar(sizeof(cproj('a')) == sizeof(double complex) ? 'D' : '?');
    tg_ok(creal(2.0f) == 2.0f);
    tg_ok(creal(7) == 7.0);
    tg_ok(cimag(2.0f) == 0.0f);
    tg_ok(cimag(7) == 0.0);
    tg_ok(conj(2.0L) == 2.0L);
    tg_ok(carg(-1) == M_PI);
    tg_ok(carg(-1.0f) == (float)M_PI);
    tg_ok(carg(1.0L) == 0.0L);
    tg_ok(creal(cproj(-INFINITY)) == INFINITY && cimag(cproj(-INFINITY)) == 0.0f);
    tg_ok(creal(cproj(3)) == 3.0);
    /* 2^24 + 1 is a double's and not a float's. */
    tg_ok(creal(16777217) == 16777217.0);
    tg_ok(creal(sqrt(16777217)) == creal(csqrt(16777217.0)));
    tg_end(0, 0);
    return 0;
}
