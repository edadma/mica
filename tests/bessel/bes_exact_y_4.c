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
    { 0, 0x0010000000000000p-53, -0x001c72feb3b7b8a2p-54, 138154870765750554e-18, 0x1p-54 },
    { 0, 0x0013000000000000p-51, 0x001068b13f5a6b10p-53, 466131103314431481e-18, 0x1p-53 },
    { 0, 0x0016000000000000p-50, -0x0015ba0ccf037ce6p-54, -435302476712074916e-18, 0x1p-54 },
    { 0, 0x001e000000000000p-49, 0x001a4ca76ffdccedp-55, -402994757088891896e-18, 0x1p-55 },
    { 0, 0x0019800000000000p-48, -0x00109aa64ba4bcb1p-56, -331587186715141549e-18, 0x1p-56 },
    { 0, 0x0010800000000000p-47, 0x001960e66181c07ep-56, -6516151562513069e-18, 0x1p-56 },
    { 0, 0x0018e00000000000p-45, -0x0010c372987d8ec1p-58, 273427645436140309e-18, 0x1p-58 },
    { 0, 0x0012a05f20000000p-19, -0x0010194b400003e9p-69, 175938925198552434e-18, 0x1p-69 },
    { 0, 0x001999999999999ap-56, -0x00188c3dd3fcf18cp-52, -287399731237893274e-18, 0x1p-52 },
    { 0, 0x0017e43c8800759cp944, -0x001ca97b6c9453b7p-554, 375806023848179653e-18, 0x1p-554 },
    { 0, 0x001ea75575af6f09p-51, 0x001a50cbba1add30p-57, -141734186667458541e-18, 0x1p-57 },
    { 0, 0x001c581dc4e72103p-50, 0x001e91b198d39ce2p-108, 6857e-18, 0x1p-62 },
    { 0, 0x0014800000000000p-47, 0x0012c56098b538adp-56, -142410814277857591e-18, 0x1p-56 },
};

static const struct v t_y1[] = {
    { 1, 0x0010000000000000p-53, -0x00178b26a2b7c4dfp-52, 144008200667537972e-18, 0x1p-52 },
    { 1, 0x0013000000000000p-51, 0x0016b450e1e688eep-56, 82319215735728070e-18, 0x1p-56 },
    { 1, 0x0016000000000000p-50, -0x001854146d501fdfp-58, -159076545884250062e-18, 0x1p-58 },
    { 1, 0x001e000000000000p-49, 0x001594533ce7dfffp-58, 72918304599492233e-18, 0x1p-58 },
    { 1, 0x0019800000000000p-48, -0x00129b30f0a9e951p-55, 454766281988160741e-18, 0x1p-55 },
    { 1, 0x0010800000000000p-47, -0x0018850bcd664558p-56, 172291171908168060e-18, 0x1p-56 },
    { 1, 0x0018e00000000000p-45, 0x001bb2ceb59cfe74p-57, -55788688122638811e-18, 0x1p-57 },
    { 1, 0x0012a05f20000000p-19, -0x0012400c36ab9b49p-71, 43042087308612842e-18, 0x1p-71 },
    { 1, 0x001999999999999ap-56, -0x0019d5f74698d59cp-50, -96589953559570695e-18, 0x1p-50 },
    { 1, 0x0017e43c8800759cp944, 0x001495b8404eb577p-551, 138381763168148271e-18, 0x1p-551 },
    { 1, 0x001ea75575af6f09p-51, 0x001a66af5c4f3fbdp-54, 353232786479275943e-18, 0x1p-54 },
    { 1, 0x001c581dc4e72103p-50, -0x001334cca0697a5bp-54, 455362701181053542e-18, 0x1p-54 },
    { 1, 0x0014800000000000p-47, 0x001a058f5cb8255cp-56, -333523268270645356e-18, 0x1p-56 },
};


int main(void)
{
    run("y0", f_y0, t_y0, 13, 1);
    run("y1", f_y1, t_y1, 13, 1);
    return 0;
}
