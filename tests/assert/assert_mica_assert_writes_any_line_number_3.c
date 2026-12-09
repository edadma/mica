// `__mica_assert` writes the line number in decimal with no leading zeros: a number past a 16-bit
// `INT_MAX` read as unsigned.
#include "test.h"
void __mica_assert(const char *, const char *, int, const char *);
int main(void) { __mica_assert("e", "f.c", 40000u, "g"); return 0; }
