// `div` rounds its quotient toward zero with either sign, so the remainder takes the numerator's sign,
// at the limits of either `int` too; `div_t`'s members are `int`s (C99 §7.20.6.2, §6.5.5p6).
#include "test.h"
#include <limits.h>
static void pdiv(div_t r) { printf("%d %d, ", r.quot, r.rem); }
int main(void) {
    pdiv(div(5, 2)); pdiv(div(-5, 2)); pdiv(div(5, -2)); pdiv(div(-5, -2)); pdiv(div(7, 7)); pdiv(div(0, 3));
    pdiv(div(-32767, 10)); pdiv(div(1, -32767)); pdiv(div(INT_MAX, 2)); pdiv(div(INT_MIN, 1)); pdiv(div(INT_MIN + 1, -1));
    printf("%u %u\n", (unsigned)sizeof(div_t), (unsigned)sizeof(div(1, 1).quot));
    return 0;
}
