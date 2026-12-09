// fgetws reads at most n - 1 characters, up to and including a new-line: with n of 1 none, storing
// the null wide character alone, with 2 one. At the end of the file before a character it answers a
// null pointer and leaves the array, as for n of 0 (C99 §7.24.3.2).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    wchar_t w[8];
    w[0] = 0xAAAA;
    pd(fgetws(w, 1, stdin) == w); pwn(w, 1);
    pd(fgetws(w, 2, stdin) == w); pwn(w, 2);
    pd(fgetws(w, 8, stdin) == w); pwn(w, 3);
    pd(fgetws(w, 8, stdin) == w); pwn(w, 2); nl();
    w[0] = 7; pd(fgetws(w, 8, stdin) == NULL); pd(fgetws(w, 0, stdin) == NULL); pu(w[0]); nl();
    return 0;
}
