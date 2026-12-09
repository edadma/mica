// difftime takes the difference without overflow and rounds it once: 2^64 - 1 seconds is 2^64 as a
// double, 2^53 + 1 is 2^53. The same at -mdouble=32, where the double is a float.
#include "test.h"
#include "time_time_prelude.h"
int main(void) {
    printf("%.0f %.0f %.0f %.0f %.0f %.0f\n", difftime(10, 3), difftime(3, 10), difftime(5, 5),
        difftime(LLONG_MAX, LLONG_MIN), difftime(LLONG_MIN, LLONG_MAX), difftime(9007199254740993LL, 0));
    return 0;
}
