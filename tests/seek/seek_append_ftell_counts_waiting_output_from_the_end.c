// Positioned away from the end and then written, an `a` or `a+` stream's waiting output still lands
// at the end, so `ftell` answers the end plus the waiting bytes before any flush. macOS's `ftell`
// answers the position it was moved to plus those bytes, where the bytes will not land, so this is
// held to its expected output alone.
#include "test.h"
#include "files_prelude.h"
static void put_ul(unsigned long v) { if (v >= 10) put_ul(v / 10); putchar('0' + (int)(v % 10)); }
static void pl(long v) { if (v < 0) { putchar('-'); put_ul(0ul - (unsigned long)v); } else put_ul((unsigned long)v); putchar(' '); }

int main(void) {
    FILE *f = fopen("f", "a");
    pd(fseek(f, 0L, SEEK_SET)); fputs("de", f); pl(ftell(f)); pl(ftell(f)); fclose(f);
    f = fopen("f", "a+");
    pd(fseek(f, 1L, SEEK_SET)); pd(fgetc(f)); pd(fseek(f, 0L, SEEK_CUR)); fputs("f", f); pl(ftell(f));
    pd(fseek(f, 0L, SEEK_CUR)); pl(ftell(f)); fclose(f); nl();
    return 0;
}
