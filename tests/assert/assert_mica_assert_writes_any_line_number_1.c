// `__mica_assert` writes the line number in decimal with no leading zeros: a single digit.
#include "test.h"
void __mica_assert(const char *, const char *, int, const char *);
int main(void) { __mica_assert("e", "f.c", 7, "g"); return 0; }
