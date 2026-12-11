/* __yalibc_remainderf's quotient loop and fmaf's 64-bit sum handed to __yalibc_packf as its top 32 bits
   with the rest jammed: fmodf, remainderf and remquof over near and far exponents, ties and
   subnormals; fmaf whose product's low half decides the rounding, cancels, or lands subnormal. */
#include "fb_prelude.h"

static void rq(float x, float y)
{
    int q;
    float r = remquof(x, y, &q);

    fb_p("remquof", r);
    printf("  q %d\n", q);
}

int main(void)
{
    T(fmodf(10.0f, 3.0f));
    T(fmodf(-10.0f, 3.0f));
    T(fmodf(5.5f, 0x1p-149f));
    T(fmodf(1e30f, 3.0f));
    T(fmodf(0x1p-140f, 0x1.8p-148f));
    T(fmodf(1.0f, 0.0f));
    T(remainderf(5.0f, 2.0f));
    T(remainderf(7.0f, 2.0f));
    T(remainderf(3.0f, 2.0f));
    T(remainderf(1e30f, 7.0f));
    T(remainderf(-0x1.8p-148f, 0x1p-148f));
    rq(10.0f, 3.0f);
    rq(-7.0f, 2.0f);
    rq(1e30f, 7.0f);
    rq(0x1.fffffep+127f, 0x1p-149f);
    T(fmaf(3.0f, 4.0f, 5.0f));
    T(fmaf(0x1.000002p+0f, 0x1.fffffcp-1f, -1.0f));
    T(fmaf(0x1.000002p+0f, 0x1.000002p+0f, 0x1p-60f));
    T(fmaf(0x1.000002p+0f, 0x1.000002p+0f, -0x1p-60f));
    T(fmaf(0x1.000002p+0f, 1.5f, 0x1p-25f));
    T(fmaf(0x1.000002p+0f, 1.5f, 0x1.000002p-25f));
    T(fmaf(0x1p-75f, 0x1p-75f, 0.0f));
    T(fmaf(0x1p-75f, 0x1.8p-75f, 0x1p-149f));
    T(fmaf(0x1.fffffep+127f, 2.0f, -0x1.fffffep+127f));
    T(fmaf(1.0f, 1.0f, -1.0f));
    return 0;
}
