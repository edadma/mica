// `posix_memalign` answers 0 and storage at a multiple of the alignment, for every power of two from
// sizeof(void *) up and size 0 too, each block its own; EINVAL for 0, 1, 3, 6 and every alignment not a
// power of two at least sizeof(void *), ENOMEM when size and alignment pass the heap — *memptr and errno
// left as they were either way (POSIX.1-2024 posix_memalign).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    void *p[8], *q = (void *)0x1234;
    int i, ok = 1, j;
    for (i = 0; i < 8; i++) {
        size_t a = (size_t)2 << i;
        pd(posix_memalign(&p[i], a, 5 + i)); ok &= (uintptr_t)p[i] % a == 0; memset(p[i], i + 1, 5 + i);
    }
    for (i = 0; i < 8; i++)
        for (j = 0; j < 5 + i; j++) ok &= ((unsigned char *)p[i])[j] == i + 1;
    pd(ok); for (i = 0; i < 8; i++) free(p[i]); nl();
    errno = 5;
    pd(posix_memalign(&q, 0, 4) == EINVAL); pd(posix_memalign(&q, 1, 4) == EINVAL); pd(posix_memalign(&q, 3, 4) == EINVAL);
    pd(posix_memalign(&q, 6, 4) == EINVAL); pd(posix_memalign(&q, 24, 4) == EINVAL); pd(q == (void *)0x1234);
    pd(posix_memalign(&q, 16, 0xFFF8) == ENOMEM); pd(posix_memalign(&q, 0x8000, 0x9000) == ENOMEM); pd(q == (void *)0x1234);
    pd(errno); pd(posix_memalign(&q, 8, 0)); pd((uintptr_t)q % 8); free(q); nl();
    return 0;
}
