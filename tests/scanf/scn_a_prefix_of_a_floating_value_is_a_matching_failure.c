// An item that only begins a floating value is a matching failure, the store untouched: a sign or a
// point alone, an exponent marker with no digit after it, `0x` with no digit, a word cut short, a
// NaN's sequence with no closing parenthesis. Read from a stream, the one character looked at past
// the item is all that is left to read: C99's `100ergs` leaves `rgs`, `infix` the `x`.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    static const char *const in[] = { "-", ".", "-.e1", "1e", "1e+", "1E-x", "0x", "0x.p1", "0x1p", "infin", "infix", "nan(a",
        "nan(a b)", "+", "e5", "x", "n", "i" };
    float f = 7;
    char s[8];
    int i;
    for (i = 0; i < 18; i++)
        pd(sscanf(in[i], "%f", &f));
    fbits(f); pd(sscanf("infx", "%f%s", &f, s)); fbits(f); ps(s); nl();
    pd(scanf("%f", &f)); pd(scanf("%s", s)); ps(s); pd(scanf("%f", &f)); pd(getchar()); pd(scanf("%f", &f)); pd(getchar()); nl();
    return 0;
}
