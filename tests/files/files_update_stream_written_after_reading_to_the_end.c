// A `+` stream read to its end may be written without a flush (C99 §7.19.5.3p6), and the write lands
// at the end.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f = fopen("f", "r+");
    while (fgetc(f) != EOF) ;
    pd(fputs("de", f) >= 0); pd(fflush(f)); pd(fgetc(f)); pd(fclose(f)); nl();
    return 0;
}
