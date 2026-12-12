/* jn: the Bessel function of the first kind of order n (POSIX.1-2024, XSI); J(-n)(x) = J(n)(-x) =
   (-1)^n J(n)(x). Orders 0 and 1 are j0 and j1. An order no greater than x comes upward from J0 and J1
   by the recurrence, which is stable there; a greater one by Miller's algorithm: the recurrence run
   downward from an order where the function is below 2^-76 of J(n), which gives J(n)/J(0) and
   J(n)/J(1), times the larger of J0 and J1 — the values rescaled by 2^-500 as they grow, so a result
   down to the subnormals is rounded once, and one below them is 0 with ERANGE. Below 2^-100 the
   function is (x/2)^n / n!. All in pairs (README.md § Bessel functions). */
#include <math.h>
#include <errno.h>
#include "__math.h"

static struct __yalibc_dd whole(double v)
{
    struct __yalibc_dd r;

    r.hi = v;
    r.lo = 0;
    return r;
}

double jn(int n, double x)
{
    struct __yalibc_dd r[2], inv, a, b, t, fm;
    long m = n, k, top;
    int minus = 0, e = 0, ex;
    double p, v;

    if (x != x)
        return x;
    if (m < 0) {
        m = -m;
        x = -x;
    }
    if (x < 0) {
        x = -x;
        minus = (int)(m & 1);
    }
    if (m == 0)
        return j0(x);
    if (m == 1) {
        v = j1(x);
        return minus ? -v : v;
    }
    if (x == 0 || x == HUGE_VAL)
        return minus ? -0.0 : 0.0;
    if (x < 0x1p-100) {
        if (m > 11) {
            errno = ERANGE;
            return minus ? -0.0 : 0.0;
        }
        p = frexp(x * 0.5, &ex);
        t = whole(1);
        for (k = 1; k <= m; k++) {
            b = __yalibc_mul_dd(t.hi, p);
            b.lo += t.lo * p;
            t = __yalibc_div_dd(b, whole(k));
        }
        v = __yalibc_scaled(t.hi + t.lo, ex * (int)m, 1);
        return minus ? -v : v;
    }
    __yalibc_bessel(x, 0, r);
    inv = __yalibc_div_dd(whole(2), whole(x));
    if ((double)m <= x) {
        a = r[0];
        b = r[1];
        for (k = 1; k < m; k++) {
            t = __yalibc_bessel_step(inv, k, b, a);
            a = b;
            b = t;
        }
        v = b.hi + b.lo;
        return minus ? -v : v;
    }
    top = m;
    p = 1;
    do {
        top++;
        p *= top / x;
    } while (p < 0x1p76);
    a = fm = whole(0);
    b = whole(1);
    /* b is f(k) and a f(k+1). */
    for (k = top; k > 0; k--) {
        if (k == m) {
            fm = b;
            e = 0;
        }
        t = __yalibc_bessel_step(inv, k, b, a);
        a = b;
        b = t;
        if (b.hi > 0x1p500 || b.hi < -0x1p500) {
            a.hi *= 0x1p-500;
            a.lo *= 0x1p-500;
            b.hi *= 0x1p-500;
            b.lo *= 0x1p-500;
            e++;
        }
    }
    if ((r[0].hi < 0 ? -r[0].hi : r[0].hi) >= (r[1].hi < 0 ? -r[1].hi : r[1].hi))
        t = __yalibc_div_dd(fm, b);
    else {
        t = __yalibc_div_dd(fm, a);
        r[0] = r[1];
    }
    b = __yalibc_mul_dd(t.hi, r[0].hi);
    v = b.hi + (b.lo + (t.hi * r[0].lo + t.lo * r[0].hi));
    if (e > 4) {
        errno = ERANGE;
        v = 0;
    } else if (e)
        v = __yalibc_scaled(v, -500 * e, 1);
    return minus ? -v : v;
}
