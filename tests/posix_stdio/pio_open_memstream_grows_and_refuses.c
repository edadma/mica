// The memory grows past the heap's first block as bytes are written; null bufp or sizep is EINVAL; with
// the heap taken a write fails with ENOMEM once the memory cannot grow — the first byte still fits in
// the block of the open's one byte, which the heap rounds up to two — and the size published stays
// with what was written (POSIX.1-2024 open_memstream).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char *p, *q;
    size_t z, y;
    int i;
    FILE *f = open_memstream(&p, &z), *g;
    for (i = 0; i < 300; i++) fputc('a' + i % 26, f);
    fclose(f); pd(z); pd(strlen(p)); pd(p[299]); free(p);
    errno = 0; pd(open_memstream(NULL, &z) == NULL); pd(errno == EINVAL); errno = 0; pd(open_memstream(&p, NULL) == NULL); pd(errno == EINVAL);
    g = open_memstream(&q, &y); exhaust();
    errno = 0; pd(fputs("abc", g)); pd(errno == ENOMEM); pd(ferror(g) != 0); fflush(g); pd(y); pd(q[0]); nl();
    return 0;
}
