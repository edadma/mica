#include <stdio.h>
#include <math.h>
int main(void) {
    long double x = 0.375L, y = 2.5L;
    int bad = 0;
    if (sinl(y) != sin(y) || cosl(y) != cos(y) || tanl(y) != tan(y) || asinl(x) != asin(x)) bad++;
    if (acosl(x) != acos(x) || atanl(y) != atan(y) || atan2l(x, y) != atan2(x, y)) bad++;
    if (sinhl(y) != sinh(y) || coshl(y) != cosh(y) || tanhl(y) != tanh(y)) bad++;
    printf("long double trigonometric: %d failed,\n", bad);
    return 0;
}
