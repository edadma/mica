// `ungetc` pushes a byte back — before any read, between reads and after the end, clearing the
// end-of-file indicator — and it is the next byte read by `fgetc` or `fread`; `ungetc(EOF)` changes
// nothing, and a value past a byte is pushed as an `unsigned char`.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    char b[4];
    FILE *f = fopen("f", "r");
    pd(ungetc('z', f)); pd(fgetc(f));
    pd(fgetc(f)); pd(ungetc('x', f)); pd(fgetc(f)); pd(fgetc(f)); nl();
    pd(fgetc(f)); pd(feof(f) != 0); pd(ungetc('y', f)); pd(feof(f) != 0); pd(fgetc(f)); pd(fgetc(f)); pd(feof(f) != 0); nl();
    pd(ungetc(EOF, f)); pd(fgetc(f)); pd(ungetc(0x1FF, f)); pd(fgetc(f)); nl();
    fclose(f);
    f = fopen("f", "r");
    pd(ungetc('q', f)); pd(fread(b, 1, 3, f)); b[3] = 0; ps(b); nl();
    fclose(f);
    return 0;
}
