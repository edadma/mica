// The buffer and size are published from the open — an empty string — and after each flush, the size
// the smaller of the position and the length; a move past the end and a write there fill the gap with
// NULs; the contents always end in a NUL; fclose publishes them a last time and the buffer is the
// caller's to free; the stream does not read (POSIX.1-2024 open_memstream).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char *p = (char *)1;
    size_t z = 99;
    FILE *f = open_memstream(&p, &z);
    pd(z); pd(p[0]); fputs("hello", f); fflush(f); pd(z); ps(p); nl();
    fprintf(f, " %d", 42); fflush(f); pd(z); ps(p); nl();
    fseek(f, 2, SEEK_SET); fflush(f); pd(z); ps(p); fputc('X', f); fflush(f); pd(z); ps(p); nl();
    fseek(f, 0, SEEK_END); fflush(f); pd(z); pd(fseek(f, 12, SEEK_SET)); fflush(f); pd(z); fputc('Y', f); fflush(f); pd(z);
    errno = 0; pd(fgetc(f)); pd(errno == EBADF); errno = 0; pd(fseek(f, -1, SEEK_SET)); pd(errno == EINVAL);
    pd(fclose(f)); pd(z); pm(p + 6, 8); free(p);
    return 0;
}
