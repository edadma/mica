// swprintf stores at most n - 1 wide characters and a null one; output of n or more is cut there and
// answered as a negative value — n of 0 stores nothing. %c and %lc of 0 write a null wide character
// (C99 §7.24.2.3).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    wchar_t w[24];
    pd(swprintf(w, 24, L"%d|%5ls|%-3lc|%c|%%", -12, L"\xE9\x20AC", (wint_t)0x416, 'q')); pwn(w, 18); nl();
    pd(swprintf(w, 6, L"%d", 12345)); pwn(w, 6); pd(swprintf(w, 5, L"%d", 12345)); pwn(w, 5); nl();
    w[0] = 7; pd(swprintf(w, 0, L"%d", 1)); pu(w[0]); pd(swprintf(w, 1, L"%d", 1)); pu(w[0]);
    pd(swprintf(w, 8, L"a%cb%lcc", 0, (wint_t)0)); pwn(w, 6); nl();
    pd(swprintf(w, 8, L"%ls", L"\xFFFF\xD7FF")); pwn(w, 3); nl();
    return 0;
}
