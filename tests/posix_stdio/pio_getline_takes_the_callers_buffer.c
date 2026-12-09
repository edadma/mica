// A buffer of the caller's: one the line and its NUL exactly fill is kept, one a byte short grown; a
// null *lineptr is allocated whatever *n says (POSIX.1-2024 getline).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char *a = malloc(5), *b = malloc(4), *c = NULL;
    size_t na = 5, nb = 4, nc = 1000;
    pd((int16_t)getline(&a, &na, stdin)); pu(na); ps(a);
    pd((int16_t)getline(&b, &nb, stdin)); pu(nb); ps(b);
    pd((int16_t)getline(&c, &nc, stdin)); pu(nc); ps(c); nl();
    return 0;
}
