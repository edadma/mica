// An `r+` stream turned around by positioning, as C99 §7.19.5.3p6 asks: read, `fseek`, write, `fseek`,
// read, mid-buffer and past the first buffer, the bytes written read back where they were put.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("f", "r+");
    int i;
    pd(fgetc(f)); pd(fgetc(f)); pd(fgetc(f));
    pd(fseek(f, 0L, SEEK_CUR)); fputs("XY", f); pl(ftell(f));
    pd(fseek(f, 0L, SEEK_CUR)); pd(fgetc(f)); pl(ftell(f)); nl();
    for (i = 6; i < 130; i++) fgetc(f);
    pl(ftell(f));
    pd(fseek(f, 0L, SEEK_CUR)); fputc('Q', f);
    pd(fseek(f, -1L, SEEK_CUR)); pd(fgetc(f)); pd(fgetc(f)); pl(ftell(f)); nl();
    rewind(f);
    for (i = 0; i < 6; i++) pd(fgetc(f));
    nl();
    fclose(f);
    return 0;
}
