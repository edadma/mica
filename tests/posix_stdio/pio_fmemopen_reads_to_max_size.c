// Read: every byte to max_size is read, a NUL among them, then the end of the file; a write fails with
// EBADF and leaves the memory alone; ftell and fseek move within it, to its end and no further, and
// never below 0 (POSIX.1-2024 fmemopen).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[11] = "hello\0worl";
    FILE *f = fmemopen(b, 11, "r");
    int i;
    for (i = 0; i < 11; i++) pd(fgetc(f));
    pd(fgetc(f)); pd(feof(f) != 0); nl();
    errno = 0; pd(fputc('x', f)); pd(errno == EBADF); pd(b[0]);
    pd(fseek(f, 3, SEEK_SET)); pd((int16_t)ftell(f)); pd(fgetc(f)); pd(fseek(f, 0, SEEK_END)); pd((int16_t)ftell(f));
    pd(fseek(f, 11, SEEK_SET)); errno = 0; pd(fseek(f, 12, SEEK_SET)); pd(errno == EINVAL); errno = 0; pd(fseek(f, -1, SEEK_SET));
    pd(errno == EINVAL); pd(fseek(f, -2, SEEK_END)); pd(fgetc(f)); pd(fclose(f)); nl();
    return 0;
}
