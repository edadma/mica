// fwscanf reads the stream's wide characters through fgetwc and pushes back the one past an item with
// ungetwc, for the next read; wscanf reads stdin (C99 §7.24.2.2, §7.24.2.12).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    wchar_t w[8];
    int a = 0;
    pd(fwscanf(stdin, L"%d %ls", &a, w)); pd(a); pwn(w, 4); pu(fgetwc(stdin)); pd(wscanf(L"%ls", w)); pwn(w, 5);
    pd(wscanf(L"%d", &a)); nl();
    return 0;
}
