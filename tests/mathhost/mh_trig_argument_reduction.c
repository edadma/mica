/* sinf, cosf and tanf across __yalibc_rem_pio2f's range, whose fraction words are 32-bit and must wrap
   there whatever the width of long: just past π/4, near π/2 and π, the nearest float to a multiple of
   π/2, large and huge arguments of both signs, FLT_MAX; below π/4 the kernels alone; an infinity is
   a NaN with EDOM. */
#include "fb_prelude.h"

int main(void)
{
    static const float x[] = {
        0.5f, 0x1.921fb6p-1f, 1.0f, -1.0f, 0x1.921fb6p+0f, 2.0f, 3.0f, 0x1.921fb6p+1f, -4.0f, 10.0f,
        100.0f, -1000.0f, 1e4f, 0x1.8p+23f, 1e6f, 0x1.f37c8ap+95f, -0x1.f37c8ap+95f, 1e30f, -1e30f,
        0x1.fffffep+127f, -0x1.fffffep+127f,
    };
    unsigned i;

    for (i = 0; i < sizeof x / sizeof x[0]; i++) {
        printf("x %u\n", i);
        T(sinf(x[i]));
        T(cosf(x[i]));
        T(tanf(x[i]));
    }
    T(sinf(INFINITY));
    T(cosf(-INFINITY));
    T(tanf(INFINITY));
    return 0;
}
