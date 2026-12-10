// freopen opens as fopen does, x and all (C11 §7.21.5.4p3): "wx" onto a file that exists fails with
// EEXIST, the stream it was given closed — its buffered bytes written first — and the file left as it
// was; "w+x" onto one that does not exist creates it, and the same FILE now writes and reads it.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *g = fopen("g", "w"), *h;
    fputs("abc", g);
    errno = 0;
    pd(freopen("f", "wx", g) == NULL); pd(errno == EEXIST);
    show("g"); putchar(' '); show("f"); nl();
    g = fopen("g", "r");
    errno = 0;
    h = freopen("n", "w+x", g);
    pd(h == g); pd(errno);
    pd(fputs("Z", h) >= 0); pd(fseek(h, 0L, SEEK_SET)); pd(fgetc(h)); pd(fclose(h));
    show("n"); nl();
    return 0;
}
