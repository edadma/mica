// One byte is pushed back at a time: a second `ungetc` before it is read answers EOF, and once it is
// read another may be pushed. A stream open only for writing refuses `ungetc`.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f = fopen("f", "r");
    pd(ungetc('x', f)); pd(ungetc('y', f)); pd(fgetc(f)); pd(ungetc('z', f)); pd(fgetc(f)); pd(fgetc(f)); nl();
    fclose(f);
    f = fopen("g", "w");
    pd(ungetc('x', f)); pd(ferror(f) != 0); nl();
    return 0;
}
