// The end-of-file indicator is set by reading past the end, the error indicator by a write to a
// stream open only for reading; `clearerr` clears both, and reading at the end sets the first again.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f = fopen("f", "r");
    pd(feof(f) != 0); pd(ferror(f) != 0);
    while (fgetc(f) != EOF) ;
    pd(feof(f) != 0); pd(ferror(f) != 0); clearerr(f); pd(feof(f) != 0); nl();
    errno = 0;
    pd(fputc('x', f)); pd(errno == EBADF); pd(ferror(f) != 0); pd(feof(f) != 0); clearerr(f); pd(ferror(f) != 0); nl();
    pd(fgetc(f)); pd(feof(f) != 0); pd(ferror(f) != 0); nl();
    fclose(f);
    f = fopen("g", "w");
    errno = 0;
    pd(fgetc(f)); pd(errno == EBADF); pd(ferror(f) != 0); pd(feof(f) != 0); nl();
    fclose(f);
    return 0;
}
