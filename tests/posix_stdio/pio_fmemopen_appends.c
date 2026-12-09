// Append: a and a+ start at the first NUL, or at max_size when there is none, and every write goes to
// the end of the contents wherever the stream was moved; a+ reads from where it was moved
// (POSIX.1-2024 fmemopen).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[8] = { 'a', 'b', 0, 'z', 'z', 'z', 'z', 'z' }, q[8];
    FILE *f = fmemopen(b, 8, "a");
    pd((int16_t)ftell(f)); fputs("cd", f); pm(b, 8);
    fseek(f, 0, SEEK_SET); fputc('X', f); pm(b, 8); pd((int16_t)ftell(f)); fclose(f); nl();
    memset(q, 'q', 8); f = fmemopen(q, 8, "a"); pd((int16_t)ftell(f)); errno = 0; pd(fputc('!', f)); pd(errno == ENOSPC); fclose(f);
    f = fmemopen(b, 8, "a+"); pd((int16_t)ftell(f)); pd(fgetc(f)); fseek(f, 1, SEEK_SET); pd(fgetc(f)); fclose(f); nl();
    return 0;
}
