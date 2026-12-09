// A size of 0: every read is at the end of the file and every write fails with ENOSPC, the memory
// untouched; a null buf takes max_size bytes from malloc, for a mode with + alone (EINVAL otherwise), and
// with the heap taken is ENOMEM; a mode starting with none of r, w and a is EINVAL; b changes nothing
// (POSIX.1-2024 fmemopen).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[4] = "xyz";
    FILE *f = fmemopen(b, 0, "w+");
    pd(f != NULL); errno = 0; pd(fputc('a', f)); pd(errno == ENOSPC); pd(fgetc(f)); pd(feof(f) != 0); pd(b[0]); fclose(f);
    f = fmemopen(b, 0, "r"); pd(fgetc(f)); fclose(f); nl();
    f = fmemopen(NULL, 8, "w+"); fputs("hi", f); rewind(f); pd(fgetc(f)); pd(fgetc(f)); pd(fgetc(f)); pd(fclose(f));
    errno = 0; pd(fmemopen(NULL, 8, "r") == NULL); pd(errno == EINVAL); errno = 0; pd(fmemopen(NULL, 8, "w") == NULL); pd(errno == EINVAL);
    errno = 0; pd(fmemopen(b, 4, "x") == NULL); pd(errno == EINVAL); errno = 0; pd(fmemopen(b, 4, "") == NULL); pd(errno == EINVAL); nl();
    f = fmemopen(b, 4, "rb"); pd(fgetc(f)); pd(fputc('a', f)); fclose(f);
    f = fmemopen(b, 4, "rb+"); fputc('A', f); fclose(f); f = fmemopen(b, 4, "r+b"); fseek(f, 1, SEEK_SET); fputc('B', f); fclose(f); ps(b); nl();
    exhaust();
    errno = 0; pd(fmemopen(NULL, 100, "w+") == NULL); pd(errno == ENOMEM); f = fmemopen(b, 4, "r"); pd(f != NULL); nl();
    return 0;
}
