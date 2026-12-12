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
    { 0, 0x0010000000000000p-55, -0x00163c21c04e0ac6p-52, -141346938426092881e-18, 0x1p-52 },
    { 0, 0x0010000000000000p-51, 0x001054ff5cd68c8dp-53, -265051224381396333e-18, 0x1p-53 },
    { 0, 0x0012000000000000p-50, -0x0018ec17fe372eefp-55, 407057728948731434e-18, 0x1p-55 },
    { 0, 0x0019000000000000p-49, -0x0015ea59b440a933p-55, 77802169030297217e-18, 0x1p-55 },
    { 0, 0x0019000000000000p-48, -0x001049b59b03489dp-55, 103664317302751439e-18, 0x1p-55 },
    { 0, 0x001e400000000000p-48, -0x001135fc613a3880p-55, -203532594995998731e-18, 0x1p-55 },
    { 0, 0x0012c80000000000p-45, -0x0010318a0aab8b1bp-56, -286693596474870873e-18, 0x1p-56 },
    { 0, 0x0010000000000000p-32, -0x0016254aebd0637ap-64, -235477222825805401e-18, 0x1p-64 },
    { 0, 0x0018800000000000p-49, -0x001a268e41542a8dp-55, 47455254338105947e-18, 0x1p-55 },
    { 0, 0x001f666666666666p-48, -0x001a48068127b60fp-56, 498356604736440167e-18, 0x1p-56 },
    { 0, 0x001193bed4dff243p-51, 0x0010aa48442f014bp-53, -160748454160701218e-18, 0x1p-53 },
    { 0, 0x00114eb56cccdecap-49, 0x0011583535c48ceap-54, -16168508605919252e-18, 0x1p-54 },
    { 0, 0x0011800000000000p-47, 0x001772d572739eb6p-57, 155369758115671331e-18, 0x1p-57 },
};

static const struct v t_y1[] = {
    { 1, 0x0010000000000000p-55, -0x0014ccbc0d628144p-50, 443429785635412408e-18, 0x1p-50 },
    { 1, 0x0010000000000000p-51, -0x001b667a39146647p-56, -346447245088615992e-18, 0x1p-56 },
    { 1, 0x0012000000000000p-50, 0x0013438a46b12235p-54, 444962945902240178e-18, 0x1p-54 },
    { 1, 0x0019000000000000p-49, -0x0013b0f8d459e289p-55, 321313887924405456e-18, 0x1p-55 },
    { 1, 0x0019000000000000p-48, -0x00194cebaa9bdcb4p-56, 121584723929698717e-18, 0x1p-56 },
    { 1, 0x001e400000000000p-48, 0x001abc58bcac2dc7p-57, 53184937917759702e-18, 0x1p-57 },
    { 1, 0x0012c80000000000p-45, -0x001fe02d213971bfp-59, -445719391695174901e-18, 0x1p-59 },
    { 1, 0x0010000000000000p-32, -0x0017019ec3e7f31cp-63, -165191829769058616e-18, 0x1p-63 },
    { 1, 0x0018800000000000p-49, -0x001bfda5436a988ep-56, -145031150945913229e-18, 0x1p-56 },
    { 1, 0x001f666666666666p-48, -0x0019ad4c18615cefp-56, 240725023708837569e-18, 0x1p-56 },
    { 1, 0x001193bed4dff243p-51, 0x001cf9f8d5e1a475p-108, 3086e-18, 0x1p-61 },
    { 1, 0x00114eb56cccdecap-49, 0x001ff73d3a7a24f9p-59, 250923445672431875e-18, 0x1p-59 },
    { 1, 0x0011800000000000p-47, 0x0010525656337088p-55, -23870723400067142e-18, 0x1p-55 },
};


int main(void)
{
    run("y0", f_y0, t_y0, 13, 1);
    run("y1", f_y1, t_y1, 13, 1);
    return 0;
}
