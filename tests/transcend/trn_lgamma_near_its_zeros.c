#include <stdio.h>
#include <math.h>
static const double X[] = { -0x1.3a7fc9600f86cp+1, -0x1.3a7fc9600f86dp+1, -0x1.5fb410a1bd901p+1, -0x1.9260dbc9e59afp+1,
    -0x1.fa471547c2fb9p+1 };
static const double E[] = { 0x1.0323b6d1fe86dp-54, -0x1.639a1f90b5649p-51, 0x1.8fb8530ba7689p-53, 0x1.e9605e3ae7a62p-50,
    -0x1.c86afafa29530p-42 };
int main(void) {
    int i, bad = 0;
    for (i = 0; i < 5; i++) {
        double d = lgamma(X[i]) - E[i];
        if (d > 0x1p-56 || d < -0x1p-56) bad++;
    }
    printf("lgamma near its zeros: 5 vectors, %d failed,\n", bad);
    return 0;
}
