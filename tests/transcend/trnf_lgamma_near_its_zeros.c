#include <stdio.h>
#include <math.h>
static const unsigned long X[] = {
    0xC01D3FE6, 0xC01D3FE5, 0xC01D3FE4, 0xC02FDA09, 0xC02FDA08, 0xC02FDA07, 0xC049306F, 0xC049306E, 0xC049306D,
    0xC07D238C, 0xC07D238B, 0xC07D238A, 0xC0814275, 0xC0814274, 0xC0814273, 0xC09FBABD, 0xC09FBABC, 0xC09FBABB,
    0xC0A04354, 0xC0A04353, 0xC0A04352, 0xC0BFF499, 0xC0BFF498, 0xC0BFF497, 0xC0C00B5A, 0xC0C00B59, 0xC0C00B58 };
static const unsigned long E[] = {
    0xB4FE9920, 0xB3F26792, 0x3485656A, 0x34A7A146, 0xB41AD05C, 0xB52138BE, 0xB609AAC3, 0xB4528315, 0x35DEB4DB,
    0x36E1768D, 0x35EEA5AA, 0xB65446F3, 0xB784C793, 0xB64CF2D6, 0x3723165D, 0x3888D01F, 0x37222E78, 0xB8408597,
    0xB89A6D69, 0xB7789067, 0x3838963C, 0x39ED7A3D, 0x38E9761E, 0xB9715EE1, 0xB9959AF7, 0x387A77D6, 0x39D448D4 };
int main(void) {
    int i, bad = 0;
    for (i = 0; i < 27; i++) {
        union { float f; unsigned long u; } x, e;
        float d;
        x.u = X[i];
        e.u = E[i];
        d = lgammaf(x.f) - e.f;
        if (d > 0x1p-28f || d < -0x1p-28f) bad++;
    }
    printf("lgammaf near its zeros: 27 vectors, %d failed,\n", bad);
    return 0;
}
