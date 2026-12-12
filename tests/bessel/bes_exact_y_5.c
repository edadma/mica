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
    { 0, 0x001c000000000000p-53, -0x0010e78893bad112p-58, -287289342034830291e-18, 0x1p-58 },
    { 0, 0x0014000000000000p-51, 0x001fe0628069e15dp-54, 77977261083824192e-18, 0x1p-54 },
    { 0, 0x001c000000000000p-50, -0x001a9291d6b706dbp-58, -1899847804308400e-18, 0x1p-58 },
    { 0, 0x0013c00000000000p-48, 0x0013f23dac1f978ap-58, -488253585320286006e-18, 0x1p-58 },
    { 0, 0x001c800000000000p-48, 0x0014749753c38c00p-56, 191486239884165253e-18, 0x1p-56 },
    { 0, 0x0014000000000000p-47, 0x00101eaf3c5200bap-55, 376220688195231341e-18, 0x1p-55 },
    { 0, 0x001f400000000000p-45, -0x00162084b39af63bp-57, 45494090088112761e-18, 0x1p-57 },
    { 0, 0x0018000000000000p19, 0x00184298cb0cf771p-89, 158974328598435539e-18, 0x1p-89 },
    { 0, 0x001199999999999ap-52, 0x0014c1c38a97c16cp-55, -73088279002138022e-18, 0x1p-55 },
    { 0, 0x0010f0cf064dd592p21, -0x00111076e7b1cb00p-89, 45146921345853112e-18, 0x1p-89 },
    { 0, 0x0016148f5b2c2e45p-50, -0x0015b1212b423035p-54, 495605797928476560e-18, 0x1p-54 },
    { 0, 0x0015b7fe4e87b02ep-50, -0x0015c7c556f0c19ap-54, 430490996955655693e-18, 0x1p-54 },
};

static const struct v t_y1[] = {
    { 1, 0x001c000000000000p-53, -0x001cbbe7eecbe3afp-53, -256372347903439195e-18, 0x1p-53 },
    { 1, 0x0014000000000000p-51, 0x0012ad720f3af3a9p-55, 189307380462090443e-18, 0x1p-55 },
    { 1, 0x001c000000000000p-50, -0x00135ee66725bb42p-54, -285732925573498778e-18, 0x1p-54 },
    { 1, 0x0013c00000000000p-48, -0x0016c926315ee48dp-55, -471234149849566772e-18, 0x1p-55 },
    { 1, 0x001c800000000000p-48, 0x001058dd46d95268p-55, -487907528717266464e-18, 0x1p-55 },
    { 1, 0x0014000000000000p-47, -0x0017baee60861bbap-60, 90545050456827359e-18, 0x1p-60 },
    { 1, 0x001f400000000000p-45, 0x001a971758d93c3dp-58, -441672776205979895e-18, 0x1p-58 },
    { 1, 0x0018000000000000p19, -0x0010c09eaaef2dabp-89, 474885092164987387e-18, 0x1p-89 },
    { 1, 0x001199999999999ap-52, -0x001656fed4e6087fp-53, -42537242026807434e-18, 0x1p-53 },
    { 1, 0x0010f0cf064dd592p21, 0x00105393befd5bf3p-91, -377115419933607068e-18, 0x1p-91 },
    { 1, 0x0016148f5b2c2e45p-50, -0x001f339cb0634244p-58, -487929805911706168e-18, 0x1p-58 },
    { 1, 0x0015b7fe4e87b02ep-50, 0x00146a40b234169cp-105, 23135e-18, 0x1p-62 },
};


int main(void)
{
    run("y0", f_y0, t_y0, 12, 1);
    run("y1", f_y1, t_y1, 12, 1);
    return 0;
}
