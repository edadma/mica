// fgetwc and getwchar read a character of any length, one the stream's buffer of 128 bytes cuts —
// the 127 bytes before it filling the first — among them, and WEOF at the end with the end-of-file
// indicator alone (C99 §7.24.3.1, §7.24.3.7).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    int n = 0;
    wint_t c;
    while ((c = getwchar()) == L'a')
        n++;
    pd(n); pu(c); pu(getwc(stdin)); pd(fgetwc(stdin) == WEOF); pd(feof(stdin) != 0); pd(ferror(stdin) != 0); nl();
    return 0;
}
