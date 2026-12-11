/* sqrtf, hypotf and cbrtf, whose radicands and scalings are 32-bit words: sqrtf of normal and
   subnormal floats, exact squares, the largest float and the negatives; hypotf's scaled pair at every
   magnitude, the far-apart shortcut and overflow; cbrtf of cubes, subnormals and negatives. */
#include "fb_prelude.h"

int main(void)
{
    T(sqrtf(2.0f));
    T(sqrtf(3.0f));
    T(sqrtf(0.5f));
    T(sqrtf(4.0f));
    T(sqrtf(10.0f));
    T(sqrtf(0x1.000002p+0f));
    T(sqrtf(0x1.fffffep+127f));
    T(sqrtf(0x1p-149f));
    T(sqrtf(0x1p-148f));
    T(sqrtf(1e-40f));
    T(sqrtf(-0.0f));
    T(sqrtf(-1.0f));
    T(sqrtf(INFINITY));
    T(hypotf(3.0f, 4.0f));
    T(hypotf(-5.0f, 12.0f));
    T(hypotf(1.0f, 1.0f));
    T(hypotf(1.0f, 0x1p-20f));
    T(hypotf(1.0f, 0x1p-40f));
    T(hypotf(0x1p100f, 3.0f));
    T(hypotf(1e30f, 1e30f));
    T(hypotf(0x1p-140f, 0x1p-140f));
    T(hypotf(0x1p-149f, 0x1p-149f));
    T(hypotf(0x1p-70f, 0x1.8p-70f));
    T(hypotf(0x1.fffffep+127f, 0x1.fffffep+127f));
    T(hypotf(0.0f, -2.0f));
    T(hypotf(-0.0f, 0.0f));
    T(hypotf(-0.0f, -0.0f));
    T(cbrtf(27.0f));
    T(cbrtf(2.0f));
    T(cbrtf(-8.0f));
    T(cbrtf(1e30f));
    T(cbrtf(1e-40f));
    T(cbrtf(-0x1p-149f));
    return 0;
}
