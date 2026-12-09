// A memory stream is a stream of the core: ungetc pushes back, a buffer setvbuf gives it holds the
// output until the flush, getline reads it, and fscanf (POSIX.1-2024 fmemopen; C99 §7.19.5.6).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[16] = "12 ab\ncd", w[8], mine[4], *p = NULL;
    size_t n = 0;
    int v = 0;
    FILE *f = fmemopen(b, 8, "r");
    pd(fscanf(f, "%d", &v)); pd(v); pd(fgetc(f)); pd(ungetc('Q', f)); pd(fgetc(f)); pd((int16_t)getline(&p, &n, f)); ps(p);
    pd((int16_t)getline(&p, &n, f)); ps(p); pd((int16_t)getline(&p, &n, f)); fclose(f); nl();
    memset(w, 'x', 8); f = fmemopen(w, 8, "w"); setvbuf(f, mine, _IOFBF, 4); fputs("abc", f); pd(w[1]); fflush(f); pd(w[1]);
    fputs("de", f); pm(w, 8); fclose(f); pm(w, 8);
    return 0;
}
