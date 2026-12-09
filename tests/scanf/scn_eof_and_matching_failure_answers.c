// The answer is the items assigned, or EOF when the input ends (or a read fails) before the first
// conversion — a suppressed one counts as a conversion, `%n` and `%%` do not; a matching failure
// answers the items assigned before it, 0 included (C99 §7.19.6.2p16).
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    int x = 0, n = 0;
    char c, s[4];
    pd(sscanf("", "%d", &x)); pd(sscanf("   ", "%d", &x)); pd(sscanf("x", "%d", &x)); pd(sscanf("5", "%d%d", &x, &n));
    pd(sscanf("5", "%*d%d", &x)); pd(sscanf("5 6", "%*d%d", &x)); pd(x); nl();
    pd(sscanf("", "")); pd(sscanf("", " ")); pd(sscanf("abc", "%*s")); pd(sscanf("", "%*s")); pd(sscanf("", "%c", &c));
    pd(sscanf("", "%[a]", s)); pd(sscanf("b", "%[a]", s)); pd(sscanf("5", "%d%%", &x)); pd(sscanf("5", "%dz", &x)); nl();
    return 0;
}
