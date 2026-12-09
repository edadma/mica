// What was written reads back: 300 bytes across the 128-byte buffer with `fputc` and `putc`, a line
// with `fputs`, `fprintf`'s count and `fwrite`'s, then `fgetc`, `getc`, `fgets` and `fread`.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f = fopen("out", "w");
    char line[64];
    int i, c;
    uint16_t sum = 0;
    for (i = 0; i < 300; i++) if (i & 1) putc('a' + i % 26, f); else fputc('a' + i % 26, f);
    pd(fputs("\nsecond line\n", f) >= 0);
    pd(fprintf(f, "%d-%s|", 42, "x"));
    pd(fwrite("tail", 1, 4, f));
    pd(fclose(f)); nl();
    f = fopen("out", "rb");
    for (i = 0; i < 300; i++) { c = i & 1 ? getc(f) : fgetc(f); sum = (uint16_t)(sum * 31 + c); }
    pu(sum); pd(fgetc(f));
    ps(fgets(line, sizeof line, f));
    pd(fread(line, 1, 64, f)); line[9] = 0; ps(line); pd(feof(f) != 0); pd(fclose(f)); nl();
    return 0;
}
