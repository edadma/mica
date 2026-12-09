// After `ungetc` `ftell` is one less (C99 §7.19.7.11p5), mid-buffer and at the buffer's end, until
// the byte is read; `fseek` from `SEEK_CUR` counts from there and drops the byte. At position 0 there
// is no position to answer.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("f", "r");
    int i;
    for (i = 0; i < 5; i++) fgetc(f);
    pd(ungetc('Q', f)); pl(ftell(f));
    pd(fgetc(f)); pl(ftell(f));
    pd(ungetc(fgetc(f), f)); pl(ftell(f));
    pd(fseek(f, 0L, SEEK_CUR)); pl(ftell(f)); pd(fgetc(f));
    ungetc('Q', f); pd(fseek(f, 2L, SEEK_CUR)); pd(fgetc(f)); pl(ftell(f)); nl();
    fseek(f, 0L, SEEK_SET);
    for (i = 0; i < 128; i++) fgetc(f);
    pd(ungetc('Q', f)); pl(ftell(f)); pd(fgetc(f)); pd(fgetc(f)); pl(ftell(f)); nl();
    rewind(f); pd(ungetc('Q', f)); pd(ftell(f) == -1L); pd(fgetc(f)); pl(ftell(f)); nl();
    fclose(f);
    return 0;
}
