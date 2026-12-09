// A wide operation first makes the stream wide-oriented, and every byte operation on it then fails as
// a wide one does on a byte stream: getchar, ungetc, fread and fscanf. `fwide` of -1 leaves it wide.
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    char b[4];
    pd(fwide(stdin, 0)); pu(fgetwc(stdin)); pd(fwide(stdin, 0)); pd(fwide(stdin, -1));
    errno = 0; pd(getchar()); pd(ferror(stdin) != 0); pd(errno == EBADF); clearerr(stdin);
    pd(ungetc('q', stdin)); pd(fread(b, 1, 1, stdin)); pd(fscanf(stdin, "%c", b)); pu(fgetwc(stdin));
    pd(fgetwc(stdin) == WEOF); pd(feof(stdin) != 0); nl();
    return 0;
}
