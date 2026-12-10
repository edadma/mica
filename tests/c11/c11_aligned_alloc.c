// aligned_alloc (C17 §7.22.3.1, DR 460): an alignment of 1, 2, 64 or 128 gives a block at a multiple
// of it, its size a multiple of the alignment or not (5, 100, 1, 0), each block holding its bytes and
// freed with free, errno left alone. An alignment this implementation does not support — 3, 6, 0, any
// that is not a power of two — answers a null pointer with errno EINVAL; a size no heap holds, at an
// alignment of 1 (malloc's) or more, a null pointer with errno ENOMEM.
#include "test.h"
#include <errno.h>
static void eol(void) { putchar('.'); nl(); }
static void *p[6];
static void try(int i, size_t a, size_t n) {
    p[i] = aligned_alloc(a, n);
    pd(p[i] != NULL); pd((uint16_t)(uintptr_t)p[i] % a); pd(errno);
    memset(p[i], 'a' + i, n);
}
static void fails(size_t a, size_t n) {
    errno = 0;
    pd(aligned_alloc(a, n) == NULL); pd(errno == EINVAL); pd(errno == ENOMEM); eol();
}
int main(void) {
    int i;
    size_t k;
    const size_t sizes[] = { 5, 5, 100, 64, 1, 0 };
    errno = 0;
    try(0, 1, 5); try(1, 2, 5); try(2, 64, 100); try(3, 64, 64); try(4, 128, 1); try(5, 64, 0); eol();
    for (i = 0; i < 6; i++) {
        int good = 1;
        for (k = 0; k < sizes[i]; k++) good &= ((unsigned char *)p[i])[k] == 'a' + i;
        pd(good);
    }
    eol();
    for (i = 0; i < 6; i++) free(p[i]);
    fails(3, 6); fails(6, 12); fails(0, 4); fails(96, 8);
    fails(1, (size_t)-1); fails(4, (size_t)-1); fails(4, (size_t)-4);
    p[0] = aligned_alloc(64, 10);
    pd(p[0] != NULL); pd((uint16_t)(uintptr_t)p[0] % 64); eol();
    free(p[0]);
    return 0;
}
