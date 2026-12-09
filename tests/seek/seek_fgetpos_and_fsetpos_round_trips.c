// `fgetpos` and `fsetpos` round trips: back to a read position, back to one with ungetc's byte
// waiting (which is dropped), to a write, and from the end of the file, clearing its indicator.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("f", "r+");
    fpos_t p, q;
    int i;
    for (i = 0; i < 5; i++) fgetc(f);
    pd(fgetpos(f, &p));
    pd(fgetc(f)); pd(fgetc(f));
    pd(fsetpos(f, &p)); pd(fgetc(f));
    for (i = 0; i < 200; i++) fgetc(f);
    pd(fgetpos(f, &q)); pd(ungetc('Q', f));
    pd(fsetpos(f, &q)); pd(fgetc(f));
    pd(fsetpos(f, &p)); fputs("Z", f);
    pd(fgetpos(f, &q)); pd(fsetpos(f, &p)); pd(fgetc(f)); nl();
    while (fgetc(f) != EOF) ;
    pd(feof(f) != 0); pd(fsetpos(f, &q)); pd(feof(f) != 0); pd(fgetc(f)); nl();
    fclose(f);
    return 0;
}
