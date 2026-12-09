// C99 §7.20.2.2: before any `srand`, `rand` runs as if `srand(1)` had been called.
#include "test.h"
#include "stdlib_prelude.h"
int main(void) {
    int a = rand(), b = rand(), c = rand();
    rand(); rand();
    srand(1);
    pd(rand() == a); pd(rand() == b); pd(rand() == c);
    nl();
    return 0;
}
