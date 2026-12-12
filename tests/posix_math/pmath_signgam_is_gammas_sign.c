/* signgam (POSIX.1-2024 lgamma, XSI): after lgamma, lgammaf or lgammal it is the sign of Γ(x) — 1 for
   a positive x, and for a negative x that is no integer -1 where the integer below x is odd (-1 < x <
   0, -3 < x < -2, …) and 1 where it is even. Each line is the argument's place in its table and
   signgam (lgamma's, then lgammal's), set to 7 before the call so that a call leaving it alone shows. A NaN, an infinity and a pole leave 1. */
#include <math.h>
#include <stdio.h>

static const double X[] = {
    0.5, 1.0, 2.0, 3.5, 100.0, 1e300, 0x1p-1074, 0x1p-60,
    -0x1p-1074, -0x1p-60, -0.5, -1.5, -2.5, -3.5, -7.5, -8.5, -9.5, -100.5, -101.5,
    -4503599627370495.5, -4503599627370494.5, -2.0000000000000004, -1.9999999999999998,
};

static const float F[] = {
    0.5f, 2.0f, 30.0f, 0x1p-149f, 0x1p-40f,
    -0x1p-149f, -0x1p-40f, -0.5f, -1.5f, -2.5f, -7.5f, -8.5f, -9.5f, -100.5f, -101.5f,
    -8388607.5f, -8388606.5f, -2.0000002f, -1.9999999f,
};

int main(void)
{
    int i;

    printf("%d\n", signgam);
    for (i = 0; i < (int)(sizeof X / sizeof X[0]); i++) {
        signgam = 7;
        lgamma(X[i]);
        printf("d%d %d", i, signgam);
        signgam = 7;
        lgammal(X[i]);
        printf(" %d\n", signgam);
    }
    for (i = 0; i < (int)(sizeof F / sizeof F[0]); i++) {
        signgam = 7;
        lgammaf(F[i]);
        printf("f%d %d\n", i, signgam);
    }
    signgam = 7;
    lgamma(0.0);
    printf("%d", signgam);
    signgam = 7;
    lgamma(-0.0);
    printf(" %d", signgam);
    signgam = 7;
    lgamma(-3.0);
    printf(" %d", signgam);
    signgam = 7;
    lgamma(-0x1p60);
    printf(" %d", signgam);
    signgam = 7;
    lgamma(HUGE_VAL);
    printf(" %d", signgam);
    signgam = 7;
    lgamma(-HUGE_VAL);
    printf(" %d", signgam);
    signgam = 7;
    lgamma(NAN);
    printf(" %d", signgam);
    signgam = 7;
    lgammaf(-3.0f);
    printf(" %d", signgam);
    signgam = 7;
    lgammaf(-HUGE_VALF);
    printf(" %d", signgam);
    signgam = 7;
    lgammaf(NAN);
    printf(" %d\n", signgam);
    return 0;
}
