/* Written by tests/gen/bessel.sysl: each function within its bound of the exact value. */#include <math.h>
#include <stdio.h>

/* A vector: the order, the argument, the exact value rounded to the type, what is left over in units
   of u, and u. */
struct v {
    int n;
    double x, e, l, u;
};

/* The count of `t`'s vectors where f is further than `bound` units from the exact value; each is
   printed with its place and its distance in thousandths of a unit. */
static void run(const char *name, double (*f)(int, double), const struct v *t, int k, double bound)
{
    int i, bad = 0;
    double d;

    for (i = 0; i < k; i++) {
        d = (f(t[i].n, t[i].x) - t[i].e) / t[i].u - t[i].l;
        if (!(d <= bound && d >= -bound)) {
            bad++;
            printf("  %d %ld\n", i, (long)(d < 1e6 && d > -1e6 ? d * 1000 : 999999999));
        }
    }
    printf("%s: %d vectors, %d failed\n", name, k, bad);
}
static double f_y0(int n, double x) { (void)n; return y0(x); }
static double f_y1(int n, double x) { (void)n; return y1(x); }

static const struct v t_y0[] = {
    { 0, 0x0010000000000000p-58, -0x0015c5126bbb0480p-51, 426163187984173588e-18, 0x1p-51 },
    { 0, 0x0018000000000000p-52, 0x00187a0b0d068368p-54, -201826510361565073e-18, 0x1p-54 },
    { 0, 0x001e000000000000p-51, 0x0015d36306fb1539p-56, 416323080782763588e-18, 0x1p-56 },
    { 0, 0x0014000000000000p-49, 0x001c80ee65a05c59p-57, -448623073833401781e-18, 0x1p-57 },
    { 0, 0x0018c00000000000p-48, -0x0012ece3a005f6e5p-55, -310878138961665426e-18, 0x1p-55 },
    { 0, 0x001e000000000000p-48, -0x001e0717d38dfb1dp-56, 449554867193773399e-18, 0x1p-56 },
    { 0, 0x0019000000000000p-46, -0x0013c64887b47b65p-56, 64949819608003642e-18, 0x1p-56 },
    { 0, 0x00181c8000000000p-39, -0x0016fca330a67b74p-60, 385901053987785242e-18, 0x1p-60 },
    { 0, 0x0018000000000000p-49, -0x001cd49385cd3fd1p-55, 491833405850657562e-18, 0x1p-55 },
    { 0, 0x0011b33333333333p-48, -0x00169e0aad11eeebp-55, 16992688506185144e-18, 0x1p-55 },
    { 0, 0x00133d152e971b40p-51, 0x0010514cf0cb0388p-53, 472027770794868043e-18, 0x1p-53 },
    { 0, 0x001c0ff5f3b47250p-50, -0x0015be7c29df2179p-58, 188884900351965406e-18, 0x1p-58 },
    { 0, 0x0010000000000000p-153, -0x001652337686c8bfp-47, 58743896659656867e-18, 0x1p-47 },
};

static const struct v t_y1[] = {
    { 1, 0x0010000000000000p-58, -0x0014623a933ec31ep-47, -101328129361695692e-18, 0x1p-47 },
    { 1, 0x0018000000000000p-52, -0x001a6343b92d8b0fp-54, 7025691082781596e-18, 0x1p-54 },
    { 1, 0x001e000000000000p-51, 0x001a9d9815adc5afp-54, -303277623032090186e-18, 0x1p-54 },
    { 1, 0x0014000000000000p-49, 0x001fdfbcc7958f3cp-55, 8400642714292760e-18, 0x1p-55 },
    { 1, 0x0018c00000000000p-48, -0x0010aa0302a7a36cp-56, -450176844506929882e-18, 0x1p-56 },
    { 1, 0x001e000000000000p-48, 0x00159cea08f03725p-56, 223214983685636711e-18, 0x1p-56 },
    { 1, 0x0019000000000000p-46, -0x0014dc7ab72edc1fp-58, -245147918136455508e-18, 0x1p-58 },
    { 1, 0x00181c8000000000p-39, 0x001259d33006881cp-60, 211389710641962744e-18, 0x1p-60 },
    { 1, 0x0018000000000000p-49, -0x001d3c1bd61d8d06p-57, -171425183412627992e-18, 0x1p-57 },
    { 1, 0x0011b33333333333p-48, 0x00105684f1fa5075p-56, 191829524354971113e-18, 0x1p-56 },
    { 1, 0x00133d152e971b40p-51, 0x001a4d9b48d8464ap-56, -419487295862182767e-18, 0x1p-56 },
    { 1, 0x001c0ff5f3b47250p-50, -0x001359e6851b36cbp-54, 102987040324892610e-18, 0x1p-54 },
    { 1, 0x0010000000000000p-153, -0x00145f306dc9c883p48, 354499523765985277e-18, 0x1p48 },
};


int main(void)
{
    run("y0", f_y0, t_y0, 13, 1);
    run("y1", f_y1, t_y1, 13, 1);
    return 0;
}
