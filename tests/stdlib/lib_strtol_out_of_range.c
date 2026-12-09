// Past `long`, `strtol` answers `LONG_MAX` or `LONG_MIN` and `ERANGE` (34), having read every digit.
// Held to C99 §7.20.1.4 at Bitty8's 32-bit `long`.
#include "test.h"
#include "strto_prelude.h"
int main(void) {
    sl("2147483648", 10); sl("-2147483649", 10); sl("99999999999999999999", 10); sl("0x100000000", 0);
    sl("-0x80000001", 0); sl("  -2147483648x", 10); sl("4294967296", 10); printf("\n");
    return 0;
}
