// An unbuffered stream positions the same way: its one-byte buffer, ungetc's byte, and a write after
// `fseek`.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("f", "r+");
    setvbuf(f, NULL, _IONBF, 0);
    pd(fgetc(f)); pd(fgetc(f)); pl(ftell(f));
    pd(ungetc('Q', f)); pl(ftell(f)); pd(fseek(f, 1L, SEEK_CUR)); pd(fgetc(f));
    pd(fseek(f, 0L, SEEK_CUR)); fputc('Z', f); pl(ftell(f)); nl();
    fclose(f);
    return 0;
}
