// `a` and `a+` write at the end wherever the stream was positioned, and `ftell` answers where the
// waiting output will land — the end plus its bytes — and after a flush, the end; `a+` reads from
// wherever it is positioned.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("f", "a");
    int i;
    fputs("de", f); pl(ftell(f));
    pd(fseek(f, 0L, SEEK_SET)); fputs("f", f); pd(fflush(f)); pl(ftell(f));
    pd(fflush(f)); pl(ftell(f)); fclose(f); nl();
    f = fopen("f", "a+");
    pd(fseek(f, 1L, SEEK_SET)); pd(fgetc(f)); pl(ftell(f));
    pd(fseek(f, 0L, SEEK_CUR)); fputs("gh", f); pd(fflush(f)); pl(ftell(f));
    pd(fseek(f, 2L, SEEK_SET)); pd(fgetc(f)); pl(ftell(f));
    pd(fseek(f, -2L, SEEK_END)); pd(fgetc(f)); pd(fgetc(f)); pd(fgetc(f)); pl(ftell(f)); fclose(f); nl();
    f = fopen("g", "a");
    for (i = 0; i < 130; i++) fputc('x', f);
    pl(ftell(f)); pd(fseek(f, 0L, SEEK_SET)); pl(ftell(f)); fclose(f); nl();
    return 0;
}
