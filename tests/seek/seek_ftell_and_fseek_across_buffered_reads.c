// `ftell` across buffered reads: at the start, mid-buffer, right at the end of the first buffer and
// one past it; `fseek` from each whence lands mid-buffer, behind the read-ahead and near the end, and
// seeking clears the end-of-file indicator.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("f", "r");
    int i;
    pl(ftell(f));
    pd(fgetc(f)); pl(ftell(f));
    for (i = 1; i < 128; i++) fgetc(f);
    pl(ftell(f));
    pd(fgetc(f)); pl(ftell(f)); nl();
    pd(fseek(f, 127L, SEEK_SET)); pd(fgetc(f)); pl(ftell(f));
    pd(fseek(f, 1L, SEEK_CUR)); pd(fgetc(f)); pl(ftell(f));
    pd(fseek(f, -3L, SEEK_CUR)); pd(fgetc(f)); pl(ftell(f)); nl();
    pd(fseek(f, 256L, SEEK_SET)); pd(fgetc(f)); pl(ftell(f));
    pd(fseek(f, -2L, SEEK_END)); pd(fgetc(f)); pl(ftell(f));
    pd(fgetc(f)); pd(fgetc(f)); pd(feof(f) != 0); pl(ftell(f));
    pd(fseek(f, 0L, SEEK_CUR)); pd(feof(f) != 0); pl(ftell(f)); nl();
    fclose(f);
    return 0;
}
