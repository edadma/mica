// A stream has no orientation until its first operation: a byte one makes it byte-oriented, and every
// wide operation on it then fails, setting the error indicator and EBADF — fgetwc, ungetwc, fgetws and
// fwscanf reading, fputwc, fputws and fwprintf writing. `fwide` of 0 asks and changes nothing, and
// `fwide` of a stream already oriented leaves it as it is (C99 §7.19.2p4-5, §7.24.3.5).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    wchar_t w[4];
    pd(fwide(stdin, 0)); pd(getchar()); pd(fwide(stdin, 0)); pd(fwide(stdin, 1));
    errno = 0; pd(fgetwc(stdin) == WEOF); pd(ferror(stdin) != 0); pd(errno == EBADF); clearerr(stdin);
    pd(ungetwc(L'x', stdin) == WEOF); pd(fgetws(w, 4, stdin) == NULL); pd(fwscanf(stdin, L"%lc", w)); pd(getchar()); nl();
    errno = 0; pd(fputwc(L'x', stdout) == WEOF); pd(errno == EBADF); pd(fputws(L"x", stdout)); pd(fwprintf(stdout, L"x") < 0);
    pd(putwchar(L'x') == WEOF); pd(fwide(stdout, 0)); nl();
    return 0;
}
