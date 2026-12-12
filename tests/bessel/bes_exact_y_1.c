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
    { 0, 0x0010000000000000p-72, -0x0011cc67a6e2b0fdp-49, 18035726630460390e-18, 0x1p-49 },
    { 0, 0x0010000000000000p-52, 0x0016980226f358dfp-56, 163815281696906585e-18, 0x1p-56 },
    { 0, 0x0018000000000000p-51, 0x00181e4f8120242ap-54, -196936144903589654e-18, 0x1p-54 },
    { 0, 0x0011400000000000p-49, 0x00115dbb3cf435e2p-54, 17556491394610345e-18, 0x1p-54 },
    { 0, 0x0018000000000000p-48, -0x00139010c1b36660p-55, 198610422850865372e-18, 0x1p-55 },
    { 0, 0x001dc00000000000p-48, -0x0017b8da318efc26p-56, 105697316634717917e-18, 0x1p-56 },
    { 0, 0x001bc00000000000p-47, -0x001a74dc34a10028p-56, -147429803190351684e-18, 0x1p-56 },
    { 0, 0x001f400000000000p-43, 0x001350ff97c08bedp-60, -66637618151755287e-18, 0x1p-60 },
    { 0, 0x0017800000000000p-49, -0x001dc14def042a97p-55, 446727102862317617e-18, 0x1p-55 },
    { 0, 0x0019333333333333p-50, -0x001cced2cb179f11p-55, -316500367025613234e-18, 0x1p-55 },
    { 0, 0x001c982eb8d417eap-53, -0x001af74bfa0f1304p-108, -1897e-18, 0x1p-61 },
    { 0, 0x001fa9534d98569cp-51, -0x0018fa8956b4b481p-107, -4729e-18, 0x1p-61 },
    { 0, 0x0019741e5ed0a976p-46, 0x00134b795a44e0aep-57, 228024824476457195e-18, 0x1p-57 },
};

static const struct v t_y1[] = {
    { 1, 0x0010000000000000p-72, -0x00145f306dca5bfep-33, 318083943854045444e-18, 0x1p-33 },
    { 1, 0x0010000000000000p-52, -0x0018ffb207d66b94p-53, -288549050472909834e-18, 0x1p-53 },
    { 1, 0x0018000000000000p-51, 0x0014c7773d150462p-54, 44940807163289746e-18, 0x1p-54 },
    { 1, 0x0011400000000000p-49, 0x00101705f01d61e9p-59, -37335370137891586e-18, 0x1p-59 },
    { 1, 0x0018000000000000p-48, 0x001b2aa6a658e801p-57, -62452570162549228e-18, 0x1p-57 },
    { 1, 0x001dc00000000000p-48, 0x001c943fda306c10p-56, -140684928205532919e-18, 0x1p-56 },
    { 1, 0x001bc00000000000p-47, 0x001bd390e7657431p-58, -247497831418858226e-18, 0x1p-58 },
    { 1, 0x001f400000000000p-43, -0x00196110516a5f99p-58, -285136111126801122e-18, 0x1p-58 },
    { 1, 0x0017800000000000p-49, -0x0019c02f640d9d0bp-65, 42008986429685637e-18, 0x1p-62 },
    { 1, 0x0019333333333333p-50, -0x001f020818fb304ep-55, 292379145713492530e-18, 0x1p-55 },
    { 1, 0x001c982eb8d417eap-53, -0x001c24371844b88ap-53, -93984256434711835e-18, 0x1p-53 },
    { 1, 0x001fa9534d98569cp-51, 0x0019c34256a12a0cp-54, -94691184446754408e-18, 0x1p-54 },
    { 1, 0x0019741e5ed0a976p-46, -0x0011bfbd6b8a8c66p-56, -361343159689213112e-18, 0x1p-56 },
};


int main(void)
{
    run("y0", f_y0, t_y0, 13, 1);
    run("y1", f_y1, t_y1, 13, 1);
    return 0;
}
