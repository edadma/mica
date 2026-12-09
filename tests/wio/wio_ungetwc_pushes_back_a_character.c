// ungetwc pushes back one wide character, a non-ASCII one too, which fgetwc reads before the stream's
// bytes; a second, and WEOF, are refused; it clears the end-of-file indicator (C99 §7.24.3.10).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    pu(ungetwc(0x20AC, stdin)); pd(ungetwc(L'q', stdin) == WEOF); pu(fgetwc(stdin)); pu(fgetwc(stdin));
    pd(ungetwc(WEOF, stdin) == WEOF); pu(ungetwc(0xE9, stdin)); pu(fgetwc(stdin)); pu(fgetwc(stdin)); nl();
    pd(fgetwc(stdin) == WEOF); pd(feof(stdin) != 0); pu(ungetwc(L'z', stdin)); pd(feof(stdin) != 0); pu(fgetwc(stdin)); nl();
    return 0;
}
