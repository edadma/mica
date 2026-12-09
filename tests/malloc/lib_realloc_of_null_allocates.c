// `realloc(NULL, n)` is `malloc(n)`: the block it answers holds `n` bytes and frees like any other.
#include "test.h"
int main(void) {
    char *p = realloc(NULL, 3);
    p[0] = 'h'; p[1] = 'i'; p[2] = 0;
    ps(p); free(p); nl();
    return 0;
}
