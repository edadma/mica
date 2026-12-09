// The bytes before an aligned block are given back as a free block of their own and its tail as malloc
// cuts one, so after freeing everything the heap is one free run again: a malloc of all of it lands where
// the first block was.
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char *a = malloc(1), *b;
    void *p, *q;
    posix_memalign(&p, 64, 4); posix_memalign(&q, 32, 40);
    pd((uintptr_t)p % 64); pd((uintptr_t)q % 32);
    free(a); free(p); free(q);
    b = malloc(150); pd(b == a); nl();
    return 0;
}
