// C99 §7.20.1.3p3 and p5: an n-char-sequence is digits, letters and underscores, so `nan(a b)` reads as
// `nan` and stops before `(`; the host reads to the parenthesis. The sign of a NaN read with `-` is
// negative (the value is negated), with any NaN's bits the canonical one's.
#include "test.h"
#include "std_prelude.h"
int main(void) {
    char *e; const char *s = "nan(a b)"; union { double d; uint64_t u; } x; union { float f; uint32_t u; } f;
    x.d = strtod(s, &e); hexn(x.u, 16); pd((int16_t)(e - s)); nl();
    x.d = strtod("-nan", &e); hexn(x.u, 16); x.d = strtod("NaN(1_x)", &e); hexn(x.u, 16); f.f = strtof("-nan(7)", &e); hexn(f.u, 8); nl();
    return 0;
}
