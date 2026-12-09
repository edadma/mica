// A byte that cannot begin or continue a character is an encoding error: fgetwc answers WEOF, sets
// EILSEQ and the error indicator, and drops the bytes read, so the next call reads on — an encoded
// surrogate's lead is read with its second byte and the third is an error of its own. A character the
// end of the file cuts is one too, with the end-of-file indicator. fputwc of a surrogate writes
// nothing, as fwprintf's %lc of one does, which answers a negative value and writes the rest of its
// output; and a character the file's
// buffer of 128 bytes cuts is written whole (C99 §7.24.3.1, §7.24.3.3, §7.19.3p14).
#include "test.h"
#include "files_prelude.h"
#include <wchar.h>
int main(void) {
    FILE *f = fopen("f", "wb");
    int i;
    fputs("a\xff" "b\xed\xa0\x80" "c\xe2\x82", f); fclose(f);
    f = fopen("f", "r");
    pu(fgetwc(f)); errno = 0; pd(fgetwc(f) == WEOF); pd(errno == EILSEQ); pd(ferror(f) != 0); pd(feof(f) != 0); clearerr(f);
    pu(fgetwc(f)); errno = 0; pd(fgetwc(f) == WEOF); pd(errno == EILSEQ); errno = 0; pd(fgetwc(f) == WEOF); pd(errno == EILSEQ);
    clearerr(f); pu(fgetwc(f)); errno = 0; pd(fgetwc(f) == WEOF); pd(errno == EILSEQ); pd(ferror(f) != 0); pd(feof(f) != 0); nl();
    fclose(f);
    f = fopen("g", "w");
    for (i = 0; i < 127; i++)
        fputwc(L'a', f);
    pu(fputwc(0x20AC, f)); errno = 0; pd(fputwc(0xD800, f) == WEOF); pd(errno == EILSEQ); pd(ferror(f) != 0); clearerr(f);
    pd(fwprintf(f, L"z%lc", (wint_t)0xDFFF) < 0); pd(fputws(L"y\x416", f)); nl();
    fclose(f);
    return 0;
}
