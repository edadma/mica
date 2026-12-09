// A position past the end may be set and read there finds the end; a write there leaves a hole of
// zeros behind it.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("h", "w+");
    int c;
    fputs("ab", f);
    pd(fseek(f, 5L, SEEK_SET)); pl(ftell(f)); fputs("c", f); pl(ftell(f));
    pd(fseek(f, 0L, SEEK_END)); pl(ftell(f)); nl();
    rewind(f);
    while ((c = fgetc(f)) != EOF) pd(c);
    nl();
    pd(fseek(f, 300L, SEEK_END)); pl(ftell(f)); pd(fgetc(f)); pd(feof(f) != 0); pl(ftell(f)); nl();
    fclose(f);
    return 0;
}
