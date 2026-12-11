/* The float transcendental members that build a power of two from its bits, read a logarithm's
   argument as a 32-bit word (__yalibc_logf_k's signed difference) or ask __yalibc_kindf whether an
   exponent is an odd integer: expf, expm1f, exp2f, the logarithms, powf of negative bases, the
   hyperbolic functions through __yalibc_ehalff, erff, erfcf, the gammas and the inverse functions. */
#include "fb_prelude.h"

int main(void)
{
    T(expf(1.0f));
    T(expf(-1.0f));
    T(expf(88.7f));
    T(expf(-103.0f));
    T(expf(89.0f));
    T(expm1f(1e-5f));
    T(expm1f(0.5f));
    T(expm1f(-2.0f));
    T(expm1f(30.0f));
    T(expm1f(60.0f));
    T(exp2f(0.5f));
    T(exp2f(-149.5f));
    T(logf(2.0f));
    T(logf(0.75f));
    T(logf(1.5f));
    T(logf(0x1.fffffep-1f));
    T(logf(0x1p-149f));
    T(logf(0x1.fffffep+127f));
    T(logf(-1.0f));
    T(logf(0.0f));
    T(log2f(3.0f));
    T(log10f(7.0f));
    T(log1pf(1e-3f));
    T(log1pf(-0.5f));
    T(powf(-2.0f, 3.0f));
    T(powf(-2.0f, 2.0f));
    T(powf(-2.0f, 0.5f));
    T(powf(-0.5f, 0x1.fffffep+23f));
    T(powf(-1.5f, 0x1p+24f));
    T(powf(2.0f, 0.5f));
    T(powf(1.5f, 100.0f));
    T(powf(0.75f, -300.0f));
    T(tanhf(0.5f));
    T(tanhf(2.0f));
    T(tanhf(-9.0f));
    T(sinhf(1.0f));
    T(sinhf(-20.0f));
    T(coshf(1.0f));
    T(coshf(20.0f));
    T(coshf(89.5f));
    T(erff(0.7f));
    T(erff(1.0f));
    T(erff(-3.0f));
    T(erfcf(1.0f));
    T(erfcf(5.0f));
    T(erfcf(-1.0f));
    T(erfcf(-2.5f));
    T(tgammaf(4.5f));
    T(tgammaf(-2.5f));
    T(lgammaf(0.5f));
    T(lgammaf(100.0f));
    T(asinf(0.5f));
    T(acosf(0.3f));
    T(atanf(2.0f));
    T(atan2f(1.0f, -1.0f));
    T(asinhf(2.0f));
    T(acoshf(2.0f));
    T(atanhf(0.5f));
    return 0;
}
