// `SEEK_END` with negative offsets reaches the last byte and the first; one byte further, a negative
// `SEEK_SET` or `SEEK_CUR` position and a whence of none of the three fail with EINVAL and leave the
// stream where it was, read-ahead and all.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("f", "r");
    pd(fseek(f, -1L, SEEK_END)); pd(fgetc(f)); pl(ftell(f));
    pd(fseek(f, -312L, SEEK_END)); pd(fgetc(f)); pl(ftell(f));
    errno = 0; pd(fseek(f, -313L, SEEK_END)); pd(errno == EINVAL); pl(ftell(f)); pd(fgetc(f)); nl();
    errno = 0; pd(fseek(f, -5L, SEEK_SET)); pd(errno == EINVAL);
    errno = 0; pd(fseek(f, -10L, SEEK_CUR)); pd(errno == EINVAL); pl(ftell(f));
    errno = 0; pd(fseek(f, 0L, 3)); pd(errno == EINVAL); pd(fgetc(f)); nl();
    fclose(f);
    return 0;
}
