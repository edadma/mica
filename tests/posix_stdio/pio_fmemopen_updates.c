// w+ reads back what it wrote, to the end of the contents and not past it; r+ keeps max_size as the end
// and writes in place with no NUL; a seek past the end of the contents but within max_size is allowed
// and a write there moves the end, the bytes between left as they were (POSIX.1-2024 fmemopen).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[8], c[8] = "abcdef";
    FILE *f;
    memset(b, 'x', 8); f = fmemopen(b, 8, "w+"); fputs("hey", f); rewind(f);
    pd(fgetc(f)); pd(fgetc(f)); pd(fgetc(f)); pd(fgetc(f)); pd(feof(f) != 0); fclose(f); nl();
    f = fmemopen(c, 8, "r+"); fseek(f, 2, SEEK_SET); fputc('X', f); pm(c, 8);
    fseek(f, 0, SEEK_CUR); pd(fgetc(f)); fseek(f, 0, SEEK_END); pd((int16_t)ftell(f)); fclose(f); nl();
    memset(b, 'x', 8); f = fmemopen(b, 8, "w+"); fputs("ab", f);
    pd(fseek(f, 5, SEEK_SET)); fputc('Z', f); pm(b, 8);
    pd(fseek(f, -1, SEEK_END)); pd(fgetc(f)); errno = 0; pd(fseek(f, 9, SEEK_SET)); pd(errno == EINVAL);
    pd(fseek(f, 8, SEEK_SET)); errno = 0; pd(fputc('q', f)); pd(errno == ENOSPC); fclose(f); nl();
    return 0;
}
