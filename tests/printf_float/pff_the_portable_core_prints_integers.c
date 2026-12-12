// Over the portable library (`tests/README.md` § Library builds) the floating hook is an ordinary reference
// to the formatter, so a program printing only integers links the formatter too; it still prints its
// integers.
#include <stdio.h>
int main(void) { printf("%d %s\n", 42, "x"); return 0; }
