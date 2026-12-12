// `strfmon` in the C locale: no currency symbol, '.' and two digits by default, '-' before a negative
// value or parentheses for (; .right rounds; #left fills with the =f character and gives a positive
// value a space where a negative one has its sign; the width pads at the left, at the right for -;
// ^ and ! change nothing; %% and ordinary characters are copied. Each line is the answer and the
// string, or the answer and errno: E2BIG (7) where the result and its NUL exceed maxsize, EINVAL (22)
// for a conversion that is none (POSIX.1-2024 strfmon).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <monetary.h>
static char b[32];
static void show(ssize_t n) { pd(n); if (n >= 0) { ps("["); ps(b); ps("]"); } else pd(errno); nl(); }
static void f(const char *format, double v) { errno = 0; show(strfmon(b, sizeof b, format, v)); }
int main(void) {
    f("%n", 123.45);
    f("%i", -123.45);
    f("%n", 0.0);
    f("%.0n", 2.75);
    f("%.3n", 1.5);
    f("%(n", -5.25);
    f("%(n", 5.25);
    f("%+n", -5.25);
    f("%+n", 5.25);
    f("%#5n", 123.45);
    f("%#5n", -123.45);
    f("%=*#5n", 123.45);
    f("%=0(#5.1n", -12.34);
    f("%=0(#5.1n", 12.34);
    f("%#2n", 12345.5);
    f("%10n", 1.5);
    f("%-10n", -1.5);
    f("%3n", 123.45);
    f("%^!n", 1234.5);
    f("%12#3.0i", -7.0);
    errno = 0; show(strfmon(b, sizeof b, "cost %n%% of %i!", 1.5, 20.0));
    errno = 0; show(strfmon(b, 6, "%n", 123.45));
    errno = 0; show(strfmon(b, 7, "%n", 123.45));
    errno = 0; show(strfmon(b, 0, "x"));
    errno = 0; show(strfmon(b, 1, ""));
    errno = 0; show(strfmon(b, 1, "x"));
    errno = 0; show(strfmon(b, 3, "ab%%"));
    errno = 0; show(strfmon(b, 9, "%10n", 1.5));
    f("%d", 1.0);
    f("%", 1.0);
    f("%=", 1.0);
    f("%5", 1.0);
    return 0;
}
