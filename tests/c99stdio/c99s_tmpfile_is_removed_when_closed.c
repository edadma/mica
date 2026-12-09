// `tmpfile` makes a new file opened "wb+" — never one that was there — which is removed when it is
// closed: by `fclose`, by `freopen`, and by `exit` for one still open (C99 §7.19.4.3).
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f = tmpfile(), *g, *h;
    pd(f != NULL); pd(fputs("abc", f)); rewind(f); pd(fgetc(f));
    g = fopen("tmp001", "r"); pd(g != NULL); pd(fgetc(g)); fclose(g);
    pd(fclose(f)); pd(fopen("tmp001", "r") == NULL); pd(errno == ENOENT); nl();
    f = tmpfile(); g = tmpfile();
    h = fopen("tmp002", "r"); pd(h != NULL); fclose(h); h = fopen("tmp003", "r"); pd(h != NULL); fclose(h);
    pd(freopen("x", "w", g) == g); pd(fopen("tmp003", "r") == NULL); nl();
    return 0;
}
