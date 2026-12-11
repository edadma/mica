/* __yalibc_cpow_k: x^y = e^(y log x) for a finite nonzero x and a finite y, every step carried as a
   pair, so what |y log x| multiplies is the logarithm's error — some 2^-66 of it, __yalibc_log_dd's —
   and not a double's (README.md § complex.h). log x = log |x| + i arg x: log |x| is half the log of
   |x|^2 = a^2 + b^2, formed as a pair (the squares exact by fma, x scaled by a power of 2 first where
   it is far from 1, the power's log added back); arg x is formed as atan2 forms it (atan2.c) but kept
   as a pair, with atan q = q - q^3/3 for a quotient q below 2^-28. w = y log x as a pair, a real y
   multiplying each part alone (cpow.c). Then e^Re w as a pair times 2^n by __yalibc_expk, cos and sin of
   Im w by __yalibc_rem_pio2 and the kernels, Im w's low part added to the reduced argument, and each
   part rounded into place once by __yalibc_scaled. A zero Im w makes the imaginary part that zero as
   the products in double sign it; an Re w past ±745, or a w no longer finite, is cexp of the product
   in double, as cpow was before, its result an infinity or a zero anyway. */
#include <complex.h>
#include <math.h>
#include "../math/__math.h"
#include "__complex.h"

#define LN2_HI 0x1.62e42fefa3800p-1
#define LN2_LO 0x1.ef35793c76730p-45
#define PI_HI 0x1.921fb54442d18p+1
#define PI_LO 0x1.1a62633145c07p-53
#define PIO2_HI 0x1.921fb54442d18p+0
#define PIO2_LO 0x1.1a62633145c07p-54
#define PIO4 0x1.921fb54442d18p-1

/* hi + lo renormalized, |hi| >= |lo| or hi 0. */
static struct __yalibc_dd dd(double hi, double lo)
{
    struct __yalibc_dd r;

    __YALIBC_FAST_TWO_SUM(r.hi, r.lo, hi, lo);
    return r;
}

static struct __yalibc_dd sum(struct __yalibc_dd a, struct __yalibc_dd b)
{
    double s, e;

    __YALIBC_TWO_SUM(s, e, a.hi, b.hi);
    return dd(s, e + (a.lo + b.lo));
}

static struct __yalibc_dd prod(double a, struct __yalibc_dd b)
{
    double p = a * b.hi;

    return dd(p, fma(a, b.hi, -p) + a * b.lo);
}

/* (a.hi + a.lo)(b.hi + b.lo) rounded to a double. */
static double round_prod(struct __yalibc_dd a, struct __yalibc_dd b)
{
    double p = a.hi * b.hi;

    return p + (fma(a.hi, b.hi, -p) + (a.hi * b.lo + a.lo * b.hi));
}

/* log sqrt(a^2 + b^2) for a, b >= 0, not both 0. */
static struct __yalibc_dd log_mod(double a, double b)
{
    double m = a > b ? a : b, aa, bb, s, e;
    struct __yalibc_dd l;
    int k = 0;

    if (m > 0x1p500 || m < 0x1p-500) {
        frexp(m, &k);
        a = scalbn(a, -k);
        b = scalbn(b, -k);
    }
    aa = a * a;
    bb = b * b;
    __YALIBC_TWO_SUM(s, e, aa, bb);
    l = dd(s, e + (fma(a, a, -aa) + fma(b, b, -bb)));
    l = __yalibc_log_dd(l.hi, l.lo);
    return sum(dd(0.5 * l.hi, 0.5 * l.lo), dd(k * LN2_HI, k * LN2_LO));
}

/* atan q for 0 <= q < 2^-28, q = n / d as a pair. */
static struct __yalibc_dd atan_tiny(double n, double d)
{
    double q = n / d;

    return dd(q, fma(-q, d, n) / d - q * q * q / 3);
}

/* atan t for t = th + tl in [0, 1] as a pair to some 2^-69: atan c + atan u with c = j/16 nearest t,
   atan c the pair __yalibc_atan_k holds for it, u = (t - c)/(1 + t c) as a pair (__yalibc_div_dd), and
   atan u = u + u^3 S(u^2) for |u| <= 1/32, S the series to its u^10 term, the two summed as pairs —
   __yalibc_atan_k's own sum being rounded to the precision atan2 needs, not to a pair's. */
static struct __yalibc_dd atan_dd(double th, double tl)
{
    struct __yalibc_dd n, d, u;
    int j = (int)(th * 16 + 0.5);
    double c = j / 16.0, p = c * th, z;

    __YALIBC_TWO_SUM(n.hi, n.lo, th - c, tl);
    __YALIBC_TWO_SUM(d.hi, d.lo, 1.0, p);
    d.lo += fma(c, th, -p) + c * tl;
    u = __yalibc_div_dd(n, d);
    z = u.hi * u.hi;
    z = u.hi * z * (-1.0 / 3 + z * (1.0 / 5 + z * (-1.0 / 7 + z * (1.0 / 9 + z * (-1.0 / 11 + z / 13)))));
    return sum(__yalibc_atan_k(c, 0, j), dd(u.hi, u.lo + z));
}

/* arg (x + iy) as a pair, x and y finite and not both 0. */
static struct __yalibc_dd arg(double x, double y)
{
    union __yalibc_dbits v;
    struct __yalibc_dd n, d, q, a, r;
    double ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
    int f;

    if (y == 0) {
        r = x < 0 ? dd(PI_HI, PI_LO) : dd(0, 0);
    } else if (x == 0) {
        r = dd(PIO2_HI, PIO2_LO);
    } else if (ay < ax * 0x1p-28) {
        a = atan_tiny(ay, ax);
        r = x > 0 ? a : sum(dd(PI_HI, PI_LO), dd(-a.hi, -a.lo));
    } else if (ax < ay * 0x1p-28) {
        a = atan_tiny(ax, ay);
        r = sum(dd(PIO2_HI, PIO2_LO), x > 0 ? dd(-a.hi, -a.lo) : a);
    } else {
        if ((ax > ay ? ax : ay) < 0x1p-900) {
            ax *= 0x1p600;
            ay *= 0x1p600;
        }
        v.d = ax > ay ? ax : ay;
        f = 1023 - (((v.b[7] & 0x7F) << 4) | (v.b[6] >> 4));
        n.hi = __yalibc_scale2(ay <= ax ? ay : ax, f);
        d.hi = __yalibc_scale2(ay <= ax ? ax : ay, f);
        n.lo = 0;
        d.lo = 0;
        q = __yalibc_div_dd(n, d);
        a = atan_dd(q.hi, q.lo);
        if (ay <= ax)
            r = x < 0 ? sum(dd(PI_HI, PI_LO), dd(-a.hi, -a.lo)) : a;
        else
            r = sum(dd(PIO2_HI, PIO2_LO), x < 0 ? a : dd(-a.hi, -a.lo));
    }
    v.d = y;
    return v.b[7] & 0x80 ? dd(-r.hi, -r.lo) : r;
}

double complex __yalibc_cpow_k(double xr, double xi, double yr, double yi)
{
    struct __yalibc_dd lr = log_mod(xr < 0 ? -xr : xr, xi < 0 ? -xi : xi), li = arg(xr, xi);
    struct __yalibc_dd wr, wi, e, r, s, c, t;
    double zero, re, im;
    int n, q = 0;

    if (yi == 0) {
        wr = prod(yr, lr);
        wi = prod(yr, li);
        zero = yr * li.hi;
    } else {
        wr = sum(prod(yr, lr), prod(-yi, li));
        wi = sum(prod(yr, li), prod(yi, lr));
        zero = yr * li.hi + yi * lr.hi;
    }
    if (!(wr.hi <= 745 && wr.hi >= -745) || !isfinite(wi.hi)) {
        double complex l = clog(CMPLX(xr, xi));

        if (yi == 0)
            return cexp(CMPLX(yr * creal(l), yr * cimag(l)));
        return cexp(CMPLX(yr, yi) * l);
    }

    e = __yalibc_expk(wr.hi, wr.lo, &n);
    if (wi.hi == 0)
        return CMPLX(__yalibc_scaled(e.hi, n, 1), zero);
    r = wi;
    if (wi.hi > PIO4 || wi.hi < -PIO4) {
        q = __yalibc_rem_pio2(wi.hi, &t) & 3;
        __YALIBC_TWO_SUM(r.hi, r.lo, t.hi, t.lo + wi.lo);
    }
    s = __yalibc_sin_k(r.hi, r.lo);
    c = __yalibc_cos_k(r.hi, r.lo);
    if (q & 1) {
        t = s;
        s = c;
        c = t;
    }
    re = round_prod(e, c);
    im = round_prod(e, s);
    re = __yalibc_scaled(q == 1 || q == 2 ? -re : re, n, 1);
    im = __yalibc_scaled(q >= 2 ? -im : im, n, 1);
    if (r.hi == 0) {
        /* Im w a multiple of π/2 to a pair's precision: the part that is 0 is cos's +0, or sin's 0
           with Im w's sign, so conj x gives conj(x^y). */
        if (q & 1)
            re = 0;
        else
            im = wi.hi < 0 ? -0.0 : 0.0;
    }
    return CMPLX(re, im);
}
