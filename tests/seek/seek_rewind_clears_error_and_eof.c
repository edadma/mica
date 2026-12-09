// `fseek` clears the end-of-file indicator but not the error indicator; `rewind` clears both.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("f", "r");
    pd(fgetc(f)); pd(fgetc(f)); pd(fgetc(f)); pd(feof(f) != 0);
    pd(fputc('x', f)); pd(ferror(f) != 0);
    pd(fseek(f, 0L, SEEK_SET)); pd(feof(f) != 0); pd(ferror(f) != 0); nl();
    fgetc(f); fgetc(f); fgetc(f); pd(feof(f) != 0);
    rewind(f); pd(feof(f) != 0); pd(ferror(f) != 0); pd(fgetc(f)); pl(ftell(f)); nl();
    fclose(f);
    return 0;
}
