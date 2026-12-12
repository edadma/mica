/* __yalibc_bessel: J0(x) and J1(x), or (`second`) Y0(x) and Y1(x), as pairs, for a finite x > 0
   (README.md § Bessel functions).

   Below 30, Miller's algorithm: the recurrence f(k-1) = (2k/x) f(k) - f(k+1) run downward from an
   order N where J_N(x) is below 2^-76 of J_0's scale, which gives every J_k(x) up to one factor, and
   the factor is 1 / (f(0) + 2 (f(2) + f(4) + ...)) since J_0 + 2 J_2 + 2 J_4 + ... = 1 (DLMF 10.12.4);
   nothing in it cancels. The second kind comes of the same values by Neumann's expansions (DLMF
   10.23.11 for Y0, and its derivative for Y1 = -Y0'), with L = log(x/2) + γ:

     Y0 = (2/π) (L J0 + 2 (J2 - J4/2 + J6/3 - ...))
     Y1 = -(2/π) (J0/x - (L - 1) J1 + sum over k >= 1 of (-1)^k (2k+1)/(k (k+1)) J(2k+1))

   From 30, Hankel's expansions (DLMF 10.17.3, 10.17.4), whose terms fall below 2^-80 before they
   grow: with s = sin x and c = cos x from the reduction and the kernels sin and cos use,

     J0 = (P0 (c + s) - Q0 (s - c)) / sqrt(π x)      Y0 = (P0 (s - c) + Q0 (c + s)) / sqrt(π x)
     J1 = (P1 (s - c) + Q1 (c + s)) / sqrt(π x)      Y1 = (Q1 (s - c) - P1 (c + s)) / sqrt(π x)

   Below 2^-100 the first terms alone: J0 = 1, J1 = x/2, Y0 = (2/π) L, Y1 = -2/(π x), which is -∞
   where it overflows. Every step is in pairs, so a result is good to some 2^-66 of the size the
   function oscillates with, sqrt(2/(π x)): within an ulp wherever it is not far smaller than that. */
#include <math.h>
#include "__math.h"

#define DD struct __yalibc_dd

static const DD PI = { 0x1921fb54442d18p-51, 0x11a62633145c07p-105 };
static const DD TWO_OVER_PI = { 0x145f306dc9c883p-53, -0x16b01ec5417056p-107 };
/* γ - log 2. */
static const DD EULER_LESS_LOG2 = { -0x1dadb014541eb2p-56, -0x1be095d05c0a81p-114 };

static DD add(DD a, DD b)
{
    DD r;
    double s, e;

    __YALIBC_TWO_SUM(s, e, a.hi, b.hi);
    e += a.lo + b.lo;
    __YALIBC_FAST_TWO_SUM(r.hi, r.lo, s, e);
    return r;
}

static DD neg(DD a)
{
    a.hi = -a.hi;
    a.lo = -a.lo;
    return a;
}

static DD mul(DD a, DD b)
{
    DD p = __yalibc_mul_dd(a.hi, b.hi), r;
    double e = p.lo + (a.hi * b.lo + a.lo * b.hi);

    __YALIBC_FAST_TWO_SUM(r.hi, r.lo, p.hi, e);
    return r;
}

static DD whole(double v)
{
    DD r;

    r.hi = v;
    r.lo = 0;
    return r;
}

/* P and Q of Hankel's expansion of order 0 (mu 0) or 1 (mu 4) at x >= 30. */
static void hankel(double x, double mu, DD *p, DD *q)
{
    DD t = whole(1);
    double a, last = 1;
    int k;

    *p = t;
    *q = whole(0);
    for (k = 1; k < 64; k++) {
        t = __yalibc_div_dd(mul(t, whole(mu - (2.0 * k - 1) * (2.0 * k - 1))), __yalibc_mul_dd(x, 8.0 * k));
        a = t.hi < 0 ? -t.hi : t.hi;
        if (a >= last)
            break;
        last = a;
        switch (k & 3) {
        case 0: *p = add(*p, t); break;
        case 1: *q = add(*q, t); break;
        case 2: *p = add(*p, neg(t)); break;
        default: *q = add(*q, neg(t)); break;
        }
        if (a < 0x1p-80)
            break;
    }
}

void __yalibc_bessel(double x, int second, DD *r)
{
    DD inv, f, g, t, s, t0, t1, l, p0, q0, p1, q1, sk, ck, sn, cs, cw, sw, amp;
    double p;
    int n, k, j;

    if (second)
        l = add(__yalibc_log_dd(x, 0), EULER_LESS_LOG2);
    if (x < 0x1p-100) {
        if (second) {
            r[0] = mul(TWO_OVER_PI, l);
            r[1] = x < 0x1p-1000 ? whole(-(TWO_OVER_PI.hi / x)) : neg(__yalibc_div_dd(TWO_OVER_PI, whole(x)));
        } else {
            r[0] = whole(1);
            r[1] = whole(x * 0.5);
        }
        return;
    }
    if (x < 30) {
        n = (int)x + 1;
        p = 1;
        do {
            p *= n / x;
            n++;
        } while (p < 0x1p76);
        n = (n + 4) & ~1;
        inv = __yalibc_div_dd(whole(2), whole(x));
        g = s = t0 = t1 = whole(0);
        f = whole(1);
        /* f is f(k) and g f(k+1). */
        for (k = n; k > 0; k--) {
            j = k >> 1;
            if (!(k & 1)) {
                s = add(s, f);
                if (second) {
                    t = __yalibc_div_dd(f, whole(j));
                    t0 = add(t0, j & 1 ? t : neg(t));
                }
            } else if (second && k >= 3) {
                t = __yalibc_div_dd(mul(f, whole(k)), whole((double)j * (j + 1)));
                t1 = add(t1, j & 1 ? neg(t) : t);
            }
            t = add(mul(mul(inv, whole(k)), f), neg(g));
            g = f;
            f = t;
        }
        s = add(add(s, s), f);
        p0 = __yalibc_div_dd(f, s);
        p1 = __yalibc_div_dd(g, s);
        if (!second) {
            r[0] = p0;
            r[1] = p1;
            return;
        }
        t0 = __yalibc_div_dd(add(t0, t0), s);
        t1 = __yalibc_div_dd(t1, s);
        r[0] = mul(TWO_OVER_PI, add(mul(l, p0), t0));
        inv.hi *= 0.5;
        inv.lo *= 0.5;
        l = add(l, whole(-1));
        r[1] = neg(mul(TWO_OVER_PI, add(add(mul(p0, inv), neg(mul(l, p1))), t1)));
        return;
    }
    hankel(x, 0, &p0, &q0);
    hankel(x, 4, &p1, &q1);
    n = __yalibc_rem_pio2(x, &t);
    sk = __yalibc_sin_k(t.hi, t.lo);
    ck = __yalibc_cos_k(t.hi, t.lo);
    switch (n & 3) {
    case 0: sn = sk; cs = ck; break;
    case 1: sn = ck; cs = neg(sk); break;
    case 2: sn = neg(sk); cs = neg(ck); break;
    default: sn = neg(ck); cs = sk; break;
    }
    cw = add(cs, sn);
    sw = add(sn, neg(cs));
    /* 1 / sqrt(π x), by a quarter of x where π x would overflow. */
    p = x > 0x1p1000 ? 0.25 : 1;
    t = mul(PI, whole(x * p));
    s = __yalibc_sqrt_dd(t.hi);
    s = add(s, whole(t.lo / (2 * s.hi)));
    amp = __yalibc_div_dd(whole(p == 1 ? 1 : 0.5), s);
    if (second) {
        r[0] = mul(amp, add(mul(p0, sw), mul(q0, cw)));
        r[1] = mul(amp, add(mul(q1, sw), neg(mul(p1, cw))));
    } else {
        r[0] = mul(amp, add(mul(p0, cw), neg(mul(q0, sw))));
        r[1] = mul(amp, add(mul(p1, sw), mul(q1, cw)));
    }
}
