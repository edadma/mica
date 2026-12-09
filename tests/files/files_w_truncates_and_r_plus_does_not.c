// `w` and `w+` empty an existing file at once; `r+` and `a` do not.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f = fopen("f", "w");
    show("f"); ps("|");
    fclose(f);
    f = fopen("g", "w+"); fputs("k", f); fclose(f);
    f = fopen("h", "r+"); fputs("K", f); fclose(f);
    f = fopen("i", "a"); fclose(f);
    nl();
    return 0;
}
