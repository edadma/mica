// Every mode C99 names, the `b` forms with `b` before and after `+`: each writes two bytes, flushes,
// reads one, and leaves the file as the mode says — `r` refuses the write and reads from the start,
// `w` and `w+` truncate, `a` and `a+` write at the end, `r+` writes over the start, and a write-only
// stream refuses the read (C99 §7.19.5.3).
#include "test.h"
#include "files_prelude.h"
static void try_mode(const char *m) {
    FILE *f;
    make("f", "hello");
    f = fopen("f", m);
    ps(m); putchar(' ');
    pd(fputs("XY", f) >= 0); pd(ferror(f) != 0); clearerr(f);
    pd(fflush(f));
    pd(fgetc(f)); pd(ferror(f) != 0); pd(feof(f) != 0);
    pd(fclose(f));
    show("f"); nl();
}
int main(void) {
    const char *modes[] = { "r", "w", "a", "r+", "w+", "a+", "rb", "wb", "ab", "r+b", "rb+", "w+b", "wb+", "a+b", "ab+" };
    int i;
    for (i = 0; i < 15; i++) try_mode(modes[i]);
    return 0;
}
