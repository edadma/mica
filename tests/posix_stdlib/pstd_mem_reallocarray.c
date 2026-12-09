// `reallocarray` is realloc of nelem × elsize, the contents kept, and refuses a product past what a
// size_t counts with ENOMEM, ptr untouched — 0x8000 × 2 and 0x8001 × 2, which would wrap to 0 and 2 —
// while a product that fits but is too large fails as realloc does; 0 elements and size 0 are
// realloc's size 0 (POSIX.1-2024 reallocarray).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    int *p = reallocarray(NULL, 4, sizeof(int)), *q;
    void *z;
    pd(p != NULL); p[3] = 7; p = reallocarray(p, 8, sizeof(int)); pd(p[3]);
    errno = 0; q = reallocarray(p, 0x8000, 2); pd(q == NULL); pd(errno == ENOMEM); pd(p[3]);
    errno = 0; q = reallocarray(p, 0x8001, 2); pd(q == NULL); pd(errno == ENOMEM);
    errno = 0; q = reallocarray(p, 0x7FFF, 2); pd(q == NULL); pd(errno == ENOMEM); pd(p[3]);
    z = reallocarray(NULL, 0, 5); pd(z != NULL); free(z); z = reallocarray(NULL, 5, 0); pd(z != NULL); free(z); nl();
    return 0;
}
