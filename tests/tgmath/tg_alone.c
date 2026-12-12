/* tgmath.h is enough by itself: it brings math.h's names with it (C17 §7.25p1), and no other header
   is included before or after. */
#include <tgmath.h>

int putchar(int c);

int main(void)
{
    float f = 4.0f;
    double d = M_PI;
    long double l = 9.0L;
    int good = sqrt(f) == 2.0f && sqrt(l) == 3.0L && fabs(cos(d) + 1.0) < 1e-6 && pow(2, 10) == 1024.0 &&
        isfinite(d) && !isnan(HUGE_VALF) && fpclassify(fma(f, f, 0)) == FP_NORMAL &&
        sizeof(sqrt(f)) == sizeof(float) && sizeof(pow(f, 1)) == sizeof(double);

    putchar(good ? 'y' : 'n');
    putchar('\n');
    return 0;
}
