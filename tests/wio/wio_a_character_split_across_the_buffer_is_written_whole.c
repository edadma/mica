// A wide stream writes each character as its multibyte character: fputwc, putwc, putwchar and fputws
// alike, one the stream's buffer of 128 bytes cuts written whole, and fwprintf's output among them
// (C99 §7.24.3.3-4, §7.24.3.8-9).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    int i;
    for (i = 0; i < 127; i++)
        fputwc(L'a', stdout);
    putwchar(0x20AC); putwc(L'z', stdout); fputws(L"\xE9\x416\n", stdout);
    fwprintf(stdout, L"%d %d\n", fwide(stdout, 0), fputws(L"", stdout));
    return 0;
}
