// `fread` answers whole elements: fewer at the end of the file, the partial one read but not counted,
// and 0 for a size or count of 0; ending exactly at the end sets no end-of-file indicator until the
// next read. `fwrite` answers its count, 0 for a size or count of 0, and 0 on a stream not open for
// writing.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    char b[16];
    FILE *f = fopen("f", "r");
    pd(fread(b, 3, 4, f)); pd(feof(f) != 0); b[9] = 0; ps(b); nl();
    pd(fread(b, 1, 5, f)); pd(fread(b, 0, 5, f)); pd(fread(b, 5, 0, f)); nl();
    fclose(f);
    f = fopen("f", "r");
    pd(fread(b, 5, 2, f)); pd(feof(f) != 0); pd(fread(b, 1, 1, f)); pd(feof(f) != 0); nl();
    pd(fwrite("ab", 1, 2, f)); pd(ferror(f) != 0); nl();
    fclose(f);
    f = fopen("g", "w");
    pd(fwrite("abcdef", 2, 3, f)); pd(fwrite("x", 0, 3, f)); pd(fwrite("x", 1, 0, f));
    pd(fread(b, 1, 1, f)); pd(ferror(f) != 0); nl();
    fclose(f);
    return 0;
}
