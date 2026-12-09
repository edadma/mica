// `ftell` across buffered writes counts the waiting output: mid-buffer, and right at the boundary
// where the full buffer was written; `fseek` writes the waiting output first, then overwrites
// mid-file, across the buffer boundary and back by `SEEK_CUR`.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("g", "w+");
    int i, c;
    for (i = 0; i < 100; i++) fputc('0' + i % 10, f);
    pl(ftell(f));
    for (; i < 128; i++) fputc('0' + i % 10, f);
    pl(ftell(f));
    for (; i < 200; i++) fputc('0' + i % 10, f);
    pl(ftell(f));
    pd(fseek(f, 50L, SEEK_SET)); fputs("ABC", f); pl(ftell(f));
    pd(fseek(f, -1L, SEEK_CUR)); fputc('D', f); pl(ftell(f)); nl();
    pd(fseek(f, 126L, SEEK_SET)); fputs("WXYZ", f); pl(ftell(f));
    pd(fseek(f, 0L, SEEK_END)); pl(ftell(f)); nl();
    rewind(f);
    for (i = 0; i < 200; i++) if ((c = fgetc(f)) < '0' || c > '9') { pd(i); pd(c); }
    nl();
    fclose(f);
    return 0;
}
