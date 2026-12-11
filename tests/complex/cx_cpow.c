/* cpow, cpowf and cpowl. Annex G.6.4.1 gives cpow no table of its own: it lets x^y be cexp(y clog x),
   so its special values are what clog's and cexp's imply — 0^0 is cexp(0 · (-∞ + i0)), NaN + i0, and
   x^0 is 1 ± i0 for a finite nonzero x. Each x is taken with its conjugate, a real y giving
   conj(x^y) for conj x; along the branch cut (x negative real) +0 takes clog's +π and -0 its -π.
   The real-y shortcut (each part of clog x multiplied alone) is then checked against the formula
   itself, cexp((y + i0) · clog x), which it is to equal wherever the product meets no 0 · ∞; where it
   does (0^2, 0^-1, ∞^2, (∞ + i)^0.5) the formula's 0 · ∞ is a NaN the shortcut never makes. With a
   complex y the function is that formula. */
#include "cx_prelude.h"

/* x^y with a real y, and whether it is cexp((y + i0) clog x). */
static void agree(const char *label, double complex x, double y)
{
    double complex s = cpow(x, CMPLX(y, 0.0));
    double complex g = cexp(CMPLX(y, 0.0) * clog(x));

    cx_d(label, s);
    printf("    %s\n", cx_same(creal(s), creal(g)) && cx_same(cimag(s), cimag(g)) ? "agrees" : "differs");
}

int main(void)
{
    const double v[][3] = {
        {0.0, 0.0, 0.0}, {-0.0, 0.0, 0.0}, {0.0, 0.0, 2.0}, {0.0, -0.0, 2.0}, {-0.0, 0.0, 2.0},
        {-0.0, -0.0, 2.0}, {0.0, 0.0, -1.0}, {-0.0, -0.0, -1.0}, {0.0, 0.0, 0.5},
        {2.0, 3.0, 0.0}, {2.0, -3.0, 0.0}, {-2.0, 0.0, 0.0}, {-2.0, -0.0, 0.0},
        {1.0, 0.0, 5.0}, {1.0, -0.0, -5.0}, {1.0, 0.0, INFINITY}, {1.0, 0.0, NAN}, {2.0, 0.0, INFINITY},
        {0.5, 0.0, INFINITY}, {2.0, 0.0, -INFINITY},
        {INFINITY, 0.0, 2.0}, {INFINITY, -0.0, 2.0}, {INFINITY, 0.0, -1.0}, {-INFINITY, 0.0, 1.0},
        {-INFINITY, -0.0, 1.0}, {INFINITY, 1.0, 0.5}, {INFINITY, -1.0, 0.5}, {INFINITY, 0.0, 0.0},
        {NAN, 0.0, 2.0}, {NAN, NAN, 1.0}, {1.0, NAN, 1.0}, {NAN, INFINITY, 1.0},
        {-4.0, 0.0, 0.5}, {-4.0, -0.0, 0.5}, {-1.0, 0.0, 1.0}, {-1.0, -0.0, 1.0}, {-1.0, 0.0, 2.0},
        {-1.0, -0.0, 2.0}, {-8.0, 0.0, 1.0 / 3}, {-8.0, -0.0, 1.0 / 3}, {-2.0, 0.0, -1.0},
        {-2.0, -0.0, -1.0}, {-0x1p-20, 0.0, 0.5}, {-0x1p-20, -0.0, 0.5},
        {2.0, 0.0, 10.0}, {0.0, 1.0, 2.0}, {0.0, -1.0, 2.0}, {3.0, 4.0, 0.5}, {3.0, -4.0, 0.5},
    };
    const double w[][4] = {
        {0.0, 1.0, 0.0, 1.0}, {0.0, -1.0, 0.0, -1.0}, {-1.0, 0.0, 0.0, 1.0}, {-1.0, -0.0, 0.0, 1.0},
        {2.0, 0.0, 1.0, 1.0}, {1.0, 1.0, 1.0, -1.0}, {0.0, 0.0, 1.0, 1.0}, {INFINITY, 0.0, 1.0, 1.0},
    };

    for (unsigned i = 0; i < sizeof v / sizeof v[0]; i++) {
        printf("x");
        cx_part(v[i][0], 17);
        cx_part(v[i][1], 17);
        cx_r("  y", v[i][2]);
        cx_dfl("  ", cpow(CMPLX(v[i][0], v[i][1]), CMPLX(v[i][2], 0.0)),
            cpowf(CMPLXF(v[i][0], v[i][1]), CMPLXF(v[i][2], 0.0f)),
            cpowl(CMPLXL(v[i][0], v[i][1]), CMPLXL(v[i][2], 0.0L)));
    }

    printf("a real y against cexp((y + i0) clog x):\n");
    agree("  0^1        ", CMPLX(0.0, 0.0), 1.0);
    agree("  0^2        ", CMPLX(0.0, -0.0), 2.0);
    agree("  0^-1       ", CMPLX(-0.0, 0.0), -1.0);
    agree("  (3+4i)^0.5 ", CMPLX(3.0, 4.0), 0.5);
    agree("  (-4+i0)^0.5", CMPLX(-4.0, 0.0), 0.5);
    agree("  (-4-i0)^0.5", CMPLX(-4.0, -0.0), 0.5);
    agree("  (1+i)^3    ", CMPLX(1.0, 1.0), 3.0);
    agree("  inf^2      ", CMPLX(INFINITY, 0.0), 2.0);
    agree("  (inf+i)^0.5", CMPLX(INFINITY, 1.0), 0.5);

    printf("a complex y, cexp(y clog x):\n");
    for (unsigned i = 0; i < sizeof w / sizeof w[0]; i++) {
        double complex x = CMPLX(w[i][0], w[i][1]), y = CMPLX(w[i][2], w[i][3]);
        double complex r = cpow(x, y), g = cexp(y * clog(x));

        printf("x");
        cx_part(w[i][0], 17);
        cx_part(w[i][1], 17);
        cx_d("  y", y);
        cx_dfl("  ", r, cpowf(CMPLXF(w[i][0], w[i][1]), CMPLXF(w[i][2], w[i][3])),
            cpowl(CMPLXL(w[i][0], w[i][1]), CMPLXL(w[i][2], w[i][3])));
        printf("    %s\n", cx_same(creal(r), creal(g)) && cx_same(cimag(r), cimag(g)) ? "agrees" : "differs");
    }
    return 0;
}
