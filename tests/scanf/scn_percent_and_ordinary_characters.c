// `%%` skips white space, as any conversion but `%c`, `%[` and `%n` does, then matches a `%`; an
// ordinary character of the format matches itself and skips nothing (C99 §7.19.6.2p5, p8).
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    int x = 0;
    pd(sscanf("  %5", "%%%d", &x)); pd(x); pd(sscanf("6 %", "%d%%", &x)); pd(x); pd(sscanf("5x", "%d%%", &x));
    pd(sscanf("x", "%%")); pd(sscanf("", "%%")); pd(sscanf(" ", "%%")); nl();
    pd(sscanf("a5", "a%d", &x)); pd(sscanf("b5", "a%d", &x)); pd(sscanf("", "a%d", &x)); pd(sscanf(" a5", "a%d", &x));
    pd(sscanf(" a7", " a%d", &x)); pd(x); pd(sscanf("a \t\n b", "a b")); nl();
    return 0;
}
