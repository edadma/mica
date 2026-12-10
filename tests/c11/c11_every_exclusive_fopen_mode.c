// C11's exclusive modes (§7.21.5.3p3, p5): each of "wx", "wbx", "w+x", "w+bx" and "wb+x" fails with
// EEXIST where the file exists, leaving it as it was, and where it does not creates it and opens it as
// the mode without x would — each writes two bytes, flushes, reads one and leaves the file as w and w+
// do. The modes C11 does not name, which this library reads in its own way: x anywhere after the first
// letter ("wxb"), x on a mode that appends ("ax", "a+x": refused where the file exists, else created
// and appended to), and x on r, which creates nothing and reads as r does, the missing file ENOENT.
#include "test.h"
#include "files_prelude.h"
static void try_mode(const char *m) {
    FILE *f;
    ps(m); putchar(' ');
    errno = 0;
    f = fopen("f", m);
    pd(f == NULL); pd(errno == EEXIST);
    errno = 0;
    f = fopen("n", m);
    pd(f != NULL); pd(errno);
    pd(fputs("XY", f) >= 0); pd(ferror(f) != 0); clearerr(f);
    pd(fflush(f));
    pd(fgetc(f)); pd(ferror(f) != 0);
    pd(fclose(f));
    show("n"); putchar(' '); show("f"); nl();
    remove("n");
}
int main(void) {
    const char *modes[] = { "wx", "wbx", "w+x", "w+bx", "wb+x", "wxb", "ax", "a+x" };
    FILE *f;
    int i;
    for (i = 0; i < 8; i++) try_mode(modes[i]);
    errno = 0;
    f = fopen("f", "rx");
    ps("rx "); pd(f != NULL); pd(errno); pd(fgetc(f)); pd(fclose(f));
    f = fopen("n", "rx");
    pd(f == NULL); pd(errno == ENOENT); show("n"); nl();
    return 0;
}
