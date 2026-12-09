// `malloc(0)` answers a pointer of its own each time, never NULL.
#include "test.h"
int main(void) {
    void *p = malloc(0), *q = malloc(0);
    pd(p != NULL); pd(q != NULL); pd(p != q);
    free(p); free(q); nl();
    return 0;
}
