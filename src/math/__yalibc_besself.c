/* __yalibc_besself: J0(x) and J1(x), or (`second`) Y0(x) and Y1(x), for a finite x > 0, in float
   arithmetic — and, compiled with __YALIBC_BESSEL_DOUBLE, the small tier's __yalibc_small_bessel in
   double arithmetic. The method is __yalibc_bessel's (Miller's algorithm with Neumann's expansions
   below the switch, Hankel's expansions from it, the first terms for a tiny x) with the type's own
   sin, cos, log and sqrt, so a result is good to a few ulps of the size the function oscillates
   with (README.md § Bessel functions). */
#include <math.h>
#include "__math.h"

#define T __YALIBC_BT
/* The switch to Hankel's expansions, the growth Miller's recurrence starts from, the size its terms
   are summed to, and the x below which the first terms are the function. */
#define SWITCH __YALIBC_BV(25, 12)
#define GROWTH __YALIBC_BV(0x1p62, 0x1p32f)
#define SMALL __YALIBC_BV(0x1p-58, 0x1p-28f)
#define TINY __YALIBC_BV(0x1p-28, 0x1p-13f)
#define TWO_OVER_PI ((T)0.63661977236758134308)
/* γ - log 2. */
#define EULER_LESS_LOG2 ((T)-0.11593151565841244881)
/* 1 / sqrt(π). */
#define INV_ROOT_PI ((T)0.56418958354775628695)

static void hankel(T x, T mu, T *p, T *q)
{
    T t = 1, a, last = 1;
    int k;

    *p = 1;
    *q = 0;
    for (k = 1; k < 40; k++) {
        t = t * (mu - (T)(2 * k - 1) * (T)(2 * k - 1)) / (x * (T)(8 * k));
        a = t < 0 ? -t : t;
        if (a >= last)
            break;
        last = a;
        switch (k & 3) {
        case 0: *p += t; break;
        case 1: *q += t; break;
        case 2: *p -= t; break;
        default: *q -= t; break;
        }
        if (a < SMALL)
            break;
    }
}

void __YALIBC_BK(T x, int second, T *r)
{
    T inv, f, g, t, s, t0, t1, l, p, p0, q0, p1, q1, sn, cs, cw, sw, amp;
    int n, k, j;

    l = second ? __YALIBC_BN(log)(x) + EULER_LESS_LOG2 : 0;
    if (x < TINY) {
        r[0] = second ? TWO_OVER_PI * l : 1;
        r[1] = second ? -(TWO_OVER_PI / x) : x * (T)0.5;
        return;
    }
    if (x < SWITCH) {
        n = (int)x + 1;
        p = 1;
        do {
            p *= (T)n / x;
            n++;
        } while (p < GROWTH);
        n = (n + 2) & ~1;
        inv = 2 / x;
        g = s = t0 = t1 = 0;
        f = 1;
        /* f is f(k) and g f(k+1). */
        for (k = n; k > 0; k--) {
            j = k >> 1;
            if (!(k & 1)) {
                s += f;
                t0 += j & 1 ? f / (T)j : -f / (T)j;
            } else if (k >= 3) {
                t = f * (T)k / ((T)j * (T)(j + 1));
                t1 += j & 1 ? -t : t;
            }
            t = (T)k * inv * f - g;
            g = f;
            f = t;
        }
        s = 2 * s + f;
        p0 = f / s;
        p1 = g / s;
        if (!second) {
            r[0] = p0;
            r[1] = p1;
            return;
        }
        r[0] = TWO_OVER_PI * (l * p0 + 2 * t0 / s);
        r[1] = -TWO_OVER_PI * (p0 / x - (l - 1) * p1 + t1 / s);
        return;
    }
    hankel(x, 0, &p0, &q0);
    hankel(x, 4, &p1, &q1);
    sn = __YALIBC_BN(sin)(x);
    cs = __YALIBC_BN(cos)(x);
    cw = cs + sn;
    sw = sn - cs;
    amp = INV_ROOT_PI / __YALIBC_BN(sqrt)(x);
    if (second) {
        r[0] = amp * (p0 * sw + q0 * cw);
        r[1] = amp * (q1 * sw - p1 * cw);
    } else {
        r[0] = amp * (p0 * cw - q0 * sw);
        r[1] = amp * (p1 * sw + q1 * cw);
    }
}
